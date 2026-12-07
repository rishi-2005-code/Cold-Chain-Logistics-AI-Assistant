"""Validate weather observations without treating missing data as safe."""
import math

def finite_number(value):
    return isinstance(value,(int,float)) and not isinstance(value,bool) and math.isfinite(value)

def validate_coordinates(latitude, longitude):
    if not finite_number(latitude) or not -90 <= latitude <= 90:
        raise ValueError("Latitude must be a finite number between -90 and 90")
    if not finite_number(longitude) or not -180 <= longitude <= 180:
        raise ValueError("Longitude must be a finite number between -180 and 180")

def format_weather(payload, latitude, longitude):
    validate_coordinates(latitude,longitude)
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
    note = "Wind threshold exceeded" if wind > 10 else "Wind threshold not exceeded"
    return (f"GPS: {latitude}, {longitude}\nExternal temperature: {temp} °C | Wind: {wind} km/h\n"
            f"Observation time: {observed if isinstance(observed,str) else 'not supplied'}\n"
            f"Illustrative wind indicator: {note}. Not a measured congestion or transit risk estimate.")
