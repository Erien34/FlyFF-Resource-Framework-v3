# FlyFF Resource Framework v3 – Architektur & Regel-Leitlinie

> **Status:** verbindlich  
> **Ziel:** Stabilisierung der Architektur, Vermeidung von AI-Drifting, Refactors und impliziten Abhängigkeiten  
> **Gültig ab:** Framework v3

---

## 1. Grundprinzip

Dieses Dokument definiert **die feste Architektur** des FlyFF Resource Framework v3.

**Ziel ist nicht maximale Abstraktion**, sondern:
- klare Verantwortlichkeiten
- reproduzierbare Verarbeitung
- phasenbasierte Transformation
- stabile Regeln als Fundament der Pipeline

> **Regeln sind die Pfeiler der Transformation.**  
> **Controller orchestrieren – Module verarbeiten.**

---

## 2. Haupt-Namespaces (Top-Level)

Das Framework besitzt **vier Haupt-Namespaces**, die strikt getrennt sind.

### 2.1 `core`
**Aufgabe:**  
Verarbeitung, Orchestrierung, Transformation

Beinhaltet:
- Controller (Phasensteuerung)
- Module (konkrete Verarbeitung)
- Rule-Applier / Matcher / Analyzer

❌ Enthält **keine reinen Datenstrukturen**

---

### 2.2 `data`
**Aufgabe:**  
Reine Datenhaltung ohne Logik

Beinhaltet:
- Datenstrukturen
- Kontexte
- Snapshots
- Indizes
- Ergebniscontainer

✔ Erlaubt: Enums, Structs  
❌ Verboten: Verarbeitung, Regeln, Controller

---

### 2.3 `plugin`
**Aufgabe:**  
Erweiterung der Verarbeitung

Beinhaltet:
- zusätzliche Rule-Sets
- Spezial-Analyzer
- projektspezifische Erweiterungen

✔ Plugins **erweitern**, ersetzen aber niemals Core-Logik

---

### 2.4 `ui`
**Aufgabe:**  
Darstellung & Interaktion

Beinhaltet:
- GUI
- Visualisierung
- Debug-Views

❌ UI enthält **keine** Fachlogik

---

## 3. Ordner = Namespace-Regel

**Namespace und Ordnerstruktur müssen übereinstimmen.**

| Namespace                     | Ordnerpfad                  |
|------------------------------|-----------------------------|
| `core::discovery`            | `src/core/discovery/`       |
| `core::rules`                | `src/core/rules/`           |
| `data::global`               | `src/data/global/`          |
| `core::analyze::text`        | `src/core/analyze/text/`    |
| `plugin::xyz`                | `src/plugin/xyz/`           |

➡️ **Kein Mischmasch. Keine Ausnahmen.**

---

## 4. Phasenmodell (Pipeline)

Das Framework arbeitet **phasenbasiert**, nicht quellenbasiert (kein V2-Modell).

### 4.1 Zentrale Steuerung

**`DataController`**
- steuert alle Phasen
- kennt **nur Controller**, keine Module

---

### 4.2 Phasen-Controller

Jede Phase besitzt **genau einen Controller**:

- `DiscoveryController`
- `ClassifyController`
- `LoadController`
- `AnalyzeController`

Der Controller:
- orchestriert Module
- kennt die Reihenfolge
- kennt aber **keine Implementierungsdetails**

---

### 4.3 Module

Module sind **das Verarbeitungsherz**.

Beispiele:
- RuleLoader
- RuleMatcher
- RuleApplier
- Analyzer

✔ Module dürfen in **mehreren Phasen** genutzt werden  
✔ Phasenspezifisches Verhalten erfolgt über Namespace-Trennung

---

## 5. Namespace-Trennung innerhalb von Phasen

Es gibt **keine phasenspezifischen Controller pro Datentyp**.

❌ `TextAnalyzeController`  
❌ `BinaryAnalyzeController`

✔ Stattdessen:

```cpp
core::analyze::text
core::analyze::binary
core::analyze::source
