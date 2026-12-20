"""Validate weather observations without treating missing data as safe."""
import math
import re
from datetime import datetime, timezone, timedelta

def finite_number(value):
    try:
        return isinstance(value,(int,float)) and not isinstance(value,bool) and math.isfinite(value)
    except OverflowError:
        return False

def validate_coordinates(latitude, longitude):
    if not finite_number(latitude) or not -90 <= latitude <= 90:
        raise ValueError("Latitude must be a finite number between -90 and 90")
    if not finite_number(longitude) or not -180 <= longitude <= 180:
        raise ValueError("Longitude must be a finite number between -180 and 180")

def format_weather(payload, latitude, longitude, *, now=None):
    validate_coordinates(latitude,longitude)
    if now is not None and (not isinstance(now, datetime) or now.utcoffset() is None):
        raise ValueError("Reference clock must be a timezone-aware datetime")
    weather = payload.get("current_weather") if isinstance(payload,dict) else None
    if not isinstance(weather,dict):
        return "Corridor weather unavailable; transit risk cannot be assessed."
    temp,wind = weather.get("temperature"),weather.get("windspeed")
    if not finite_number(temp) or not finite_number(wind) or wind < 0:
        return "Incomplete or invalid corridor weather; transit risk cannot be assessed."
    units = payload.get("current_weather_units", {})
    if not isinstance(units,dict) or units.get("temperature","°C") != "°C" or units.get("windspeed","km/h") != "km/h":
        return "Unexpected weather units; transit risk cannot be assessed."
    observed = weather.get("time")
    freshness = "Observation freshness unknown"
    if isinstance(observed,str) and re.fullmatch(r"\d{4}-\d{2}-\d{2}T\d{2}:\d{2}(?::\d{2}(?:\.\d{1,6})?)?(?:Z|[+-]\d{2}:\d{2})?",observed):
        try:
            timestamp=datetime.fromisoformat(observed.replace("Z","+00:00"))
            observed=timestamp.isoformat()
            if timestamp.tzinfo is None and type(payload.get("utc_offset_seconds")) is int and payload["utc_offset_seconds"]==0:
                timestamp=timestamp.replace(tzinfo=timezone.utc)
            if timestamp.tzinfo is not None:
                age=(now or datetime.now(timezone.utc))-timestamp
                if age>timedelta(hours=2) or age<timedelta(minutes=-15):
                    return "Stale or future-dated corridor weather; transit risk cannot be assessed."
                freshness="Observation timestamp within freshness window"
        except (ValueError,OverflowError):
            observed=None
    else:
        observed=None
    note = "Wind threshold exceeded" if wind > 10 else "Wind threshold not exceeded"
    return (f"GPS: {latitude}, {longitude}\nExternal temperature: {temp} °C | Wind: {wind} km/h\n"
            f"Observation time: {observed if isinstance(observed,str) else 'not supplied'}\n"
            f"{freshness}.\n"
            f"Illustrative wind indicator: {note}. Not a measured congestion or transit risk estimate.")
