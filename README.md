# Cold Chain Logistics AI Assistant (FDE Project)

An enterprise-grade Forward Deployed Engineer (FDE) AI Assistant designed for monitoring, incident triage, and automated resolution in temperature-sensitive cold chain supply networks. Powered by **LangGraph**, **Pinecone**, **MSSQL**, and **Streamlit**.

---

## 📌 Features & Architecture

- **Autonomous Agentic Workflow**: Multi-agent decision logic with **LangGraph** to coordinate between telemetry anomalies, knowledge base runbooks, and enterprise database lookups.
- **Vector Search (RAG)**: Uses **Pinecone** for semantically matching incident symptoms to cold-chain standard operating procedures (SOPs) and runbooks.
- **Enterprise SQL Integration**: Queries shipment history, sensor logs, and fleet metadata stored in **Microsoft SQL Server (MSSQL)**.
- **Interactive Dashboard**: Real-time **Streamlit** user interface for dispatchers and fleet engineers.
- **Cloud Ready**: Configured for deployment on **AWS EC2** with Docker containerized MSSQL.

---

## 📂 Project Structure

```
cold-chain-logistics-FDE-Project/
├── .github/workflows/       # GitHub Actions automated deployment
├── data/                    # Dataset sources, historical sensor data
├── docs/                    # Architectural guides and instructions
├── scripts/                 # Data ingestion and setup scripts
├── src/                     # Core application, agents, tools, and Streamlit UI
├── notes.pdf                # Technical architecture notes and diagrams
└── requirements.txt         # Project dependencies
```

---

## 🚀 Quickstart

### 1. Installation

```bash
git clone https://github.com/Aarshpatel12/cold-chain-logistics-FDE-Project.git
cd cold-chain-logistics-FDE-Project
python -m venv venv
source venv/bin/activate  # On Windows: .\venv\Scripts\activate
pip install -r requirements.txt
```

### 2. Environment Variables

Create a `.env` file in the root directory:

```env
PINECONE_API_KEY=your_pinecone_api_key
GROQ_API_KEY=your_groq_api_key
MSSQL_SERVER=localhost
MSSQL_PORT=1433
MSSQL_USER=sa
MSSQL_PASSWORD=FdeEnterprisePass123!
MSSQL_DATABASE=master
```

### 3. Spin up MSSQL Database (Docker)

```bash
docker run -e "ACCEPT_EULA=Y" -e "MSSQL_SA_PASSWORD=FdeEnterprisePass123!" -p 1433:1433 --name legacy-mssql -d mcr.microsoft.com/mssql/server:2022-latest
```

Ingest the sample telemetry and runbooks:

```bash
python scripts/ingest_legacy_data.py
```

### 4. Run the Application

```bash
streamlit run src/ui.py
```
