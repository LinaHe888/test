# Lina He – Subsystem Architecture Diagram

> **Subsystems:** Admin Interface · Leaderboard · Score Persistence · Frontend Integration

```mermaid
flowchart TD
    %% ── FRONTEND LAYER ──
    subgraph FE ["🖥️ Frontend Layer"]
        AD["**Admin Dashboard**\n`9ab00a1`"]
        QP["**Quiz Page**\n`69c2fce` · Context + Reducer"]
        LP["**Leaderboard Page**\n`7108eee` · Route Integration"]
        TT["**Theme Toggle** *(persistent)*\n`771e95a` · `e1ddf98`"]
    end

    %% ── BACKEND LAYER ──
    subgraph BE ["⚙️ Backend Layer"]
        AR["**Admin Routes**\n`2bf7304`"]
        RBAC["**RBAC Middleware**\n`41f16b6` · Role-based access"]
        AC["**Admin Controller**\n`45dfbd8` · Question CRUD"]
        QSS["**Question Storage Service**\n`eed7477` · Shared service"]
        QC["**Quiz Controller**\n`68e1220` · MongoDB-only + validation"]
        LA["**Leaderboard API**\n`693b27d` · Aggregation endpoint"]
        SM["**Score Model**\n`3d3784a` · Attempt persistence"]
    end

    %% ── DATA LAYER ──
    subgraph DB ["🗄️ Data Layer"]
        MDB[("**MongoDB**")]
        QD["Question Bank"]
        QA["Quiz Attempts"]
        LB["Leaderboard Output"]
    end

    %% ── FRONTEND → BACKEND ──
    AD -->|"HTTP request"| AR
    QP -->|"submit answers"| QC
    LP -->|"fetch rankings"| LA

    %% ── BACKEND INTERNALS ──
    AR --> RBAC
    AR --> AC
    AC --> QSS
    QC --> SM
    QC -->|"read questions"| QSS
    LA -.->|"aggregate scores"| SM

    %% ── BACKEND → DATA ──
    QSS --> MDB
    SM --> MDB

    %% ── DATA LAYER ──
    MDB --> QD
    MDB --> QA
    MDB --> LB

    %% ── DATA → FRONTEND (return flow) ──
    LB -.->|"rankings response"| LP
    QD -.->|"questions response"| QP

    %% ── CROSS-CUTTING: THEME ──
    TT -. "applies to" .-> AD
    TT -. "applies to" .-> QP
    TT -. "applies to" .-> LP

    %% ── STYLING ──
    classDef purple fill:#EEEDFE,stroke:#534AB7,color:#3C3489
    classDef teal   fill:#E1F5EE,stroke:#0F6E56,color:#085041
    classDef amber  fill:#FAEEDA,stroke:#854F0B,color:#633806
    classDef gray   fill:#F1EFE8,stroke:#5F5E5A,color:#444441
    classDef coral  fill:#FAECE7,stroke:#993C1D,color:#712B13
    classDef db     fill:#F1EFE8,stroke:#888780,color:#2C2C2A

    class AD,AR,AC,QSS purple
    class QP,LP,QC,LA teal
    class SM,QA,LB amber
    class TT,MDB gray
    class RBAC coral
    class QD db
```

---

## Commit Reference

| Commit | Description | Layer |
|--------|-------------|-------|
| `45dfbd8` | Admin controller – question CRUD | Backend |
| `2bf7304` | Admin routes | Backend |
| `41f16b6` | Role-based access control (RBAC middleware) | Backend |
| `9ab00a1` | Admin dashboard page | Frontend |
| `693b27d` | Leaderboard endpoint (quiz API) | Backend |
| `7108eee` | Leaderboard aggregation + frontend route integration | Full-stack |
| `3d3784a` | Score model for quiz attempt persistence | Backend |
| `69c2fce` | Quiz state management with Context + Reducer | Frontend |
| `771e95a` | Persistent dark/light theme toggle | Frontend |
| `e1ddf98` | Theme behaviour refinement | Frontend |
| `050ae4c` | Admin route restriction improvement | Frontend |
| `68e1220` | MongoDB-only persistence + stronger quiz validation | Backend |
| `eed7477` | Shared question storage service | Backend |
