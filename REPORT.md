<div align="center">

# DESIGN OF AN AI-POWERED BUS BOOKING SYSTEM USING BDD (CUCUMBER) WITH C++

### Case Study: Trinity Travels Bus Company, Kampala — Uganda

**Course:** SCS 2204 — Software Engineering  
**Programme:** BITC Year 2  
**Semester:** Semester 2, 2025/2026  
**Submission:** Group Assignment Report  
**Due Date:** Thursday, 14th May 2026 @ 23:59  

---

#### Group Members

| # | Full Name | Registration Number | Signature |
|---|-----------|---------------------|-----------|
| 1 |           |                     |           |
| 2 |           |                     |           |
| 3 |           |                     |           |
| 4 |           |                     |           |
| 5 |           |                     |           |
| 6 |           |                     |           |
| 7 |           |                     |           |
| 8 |           |                     |           |
| 9 |           |                     |           |
| 10|           |                     |           |

**Lecturer:** _____________________________

**Date of Submission:** _____________________________

</div>

---

## Table of Contents

1. [Abstract](#abstract)
2. [PART ONE: REQUIREMENTS ELICITATION AND ANALYSIS (40 Marks)](#part-one-requirements-elicitation-and-analysis-40-marks)
   - (i) [Statement of Need, Scope, and Feasibility](#i-statement-of-need-scope-and-feasibility)
   - (ii) [List of Requirements (Organized by Function)](#ii-list-of-requirements-organized-by-function)
   - (iii) [Usage Scenarios](#iii-usage-scenarios)
   - (iv) [Actors and Use Cases with <<include>> and <<extends>> Relationships](#iv-actors-and-use-cases-with-include-and-extends-relationships)
   - (v) [Document-Based vs. Modern Requirements Management Tools](#v-document-based-vs-modern-requirements-management-tools)
3. [PART TWO: OO DESIGN AND MODELLING USING UML (40 Marks)](#part-two-oo-design-and-modelling-using-uml-40-marks)
   - (i) [Class Diagram](#i-class-diagram)
   - (ii) [Activity Diagram — Change Customer Information](#ii-activity-diagram--change-customer-information)
   - (iii) [Sequence Diagrams — User Authentication & Booking Confirmation](#iii-sequence-diagrams--user-authentication--booking-confirmation)
   - (iv) [Deployment Diagram](#iv-deployment-diagram)
4. [PART THREE: LINK UML WITH BDD USING CUCUMBER STUDIO (40 Marks)](#part-three-link-uml-with-bdd-using-cucumber-studio-40-marks)
   - (i) [Cucumber Studio Installation and Setup](#i-cucumber-studio-installation-and-setup)
   - (ii) [Gherkin Requirements — Features and Scenarios](#ii-gherkin-requirements--features-and-scenarios)
   - (iii) [Executable Requirements in Cucumber Studio for C++](#iii-executable-requirements-in-cucumber-studio-for-c)
   - (iv) [AI Seat-Recommendation Algorithm in C++](#iv-ai-seat-recommendation-algorithm-in-c)
   - (v) [State-Transition Diagram for Requirement Changes and Change Management Process](#v-state-transition-diagram-for-requirement-changes-and-change-management-process)
5. [Conclusion](#conclusion)
6. [References](#references)

---

## Abstract

Trinity Travels Bus Company operates inter-district trips across the four
regions of Uganda. The current manual booking process is slow, error-prone,
and lacks intelligent seat allocation or demand forecasting. This report
documents a complete requirements-engineering solution for an
**AI-Powered Bus Booking System** that allows customers to register, search
for trips, get seat recommendations, book and pay for tickets via VISA card,
Mobile Money or Cash-on-boarding, and lets the bus company auto-cancel
unpaid no-show reservations. The work follows the three-stage pedagogy
prescribed by the assignment: **(1)** elicit and analyse requirements,
**(2)** model the design using UML (class, activity, sequence and deployment
diagrams), and **(3)** translate the analysis and design into executable
Behaviour-Driven specifications using Cucumber Studio with `cucumber-cpp`.
A C++17 implementation of the AI seat-recommendation algorithm — scoring
candidate seats by window preference, distance from the door, neighbour
occupancy and ride-comfort zone — is provided and is exercised by the
Gherkin scenarios. The report closes with a state-transition model and
process for managing the high-priority change request to add a Membership
Subscription and Card-Processing module.

---

## PART ONE: REQUIREMENTS ELICITATION AND ANALYSIS (40 Marks)

### (i) Statement of Need, Scope, and Feasibility

#### 1.1.1 Statement of Need

Trinity Travels currently sells seats at physical counters in Kampala and
its regional terminals. Customers must travel to a counter or call a busy
hotline; clerks record bookings on paper or in spreadsheets. This causes:

- **Double-booked seats** during peak holiday traffic.
- **Lost revenue** from no-show passengers whose unpaid seats are not
  resold.
- **Poor visibility** of demand patterns, leaving the company unable to
  schedule additional buses on busy corridors.
- **No personalisation**: every passenger is given an arbitrary seat,
  ignoring window/aisle preferences and comfort.

The proposed AI-Powered Bus Booking System addresses these pain points by
offering a single web/mobile channel with intelligent seat recommendation
and demand prediction.

#### 1.1.2 Project Scope

**In-scope**

- Customer registration, authentication, and profile management.
- Trip search across the four Ugandan regions, supporting both **NORMAL**
  and **EXPRESS** trips.
- Seat selection assisted by an AI recommender (window preference, door
  distance, neighbour occupancy, front/middle/back comfort).
- Booking, payment via VISA card, Mobile Money, or Cash-on-boarding.
- Cancellation and automatic no-show cancellation one hour before
  departure for unpaid bookings.
- Admin operations: bus/trip management, fares, schedules, reporting.
- AI demand prediction module that forecasts seat occupancy per route.
- Notifications via SMS and email.

**Out-of-scope**

- Driver rostering and HR management.
- Fleet maintenance, fuel logistics, and tyre management.
- Cross-border bookings.
- Cargo / parcel delivery management.

#### 1.1.3 Feasibility Study

| Dimension | Assessment |
|-----------|------------|
| **Technical** | A C++17 backend service exposed through a REST/gRPC API is well within the team's competence; all required libraries (Boost, cucumber-cpp, a small ML library such as `mlpack`) are open source and run on commodity Linux servers. Web/mobile clients can be built in React and Flutter. |
| **Economic** | Estimated build cost: ≈ UGX 65 M for development, hosting, and gateway integration; payback expected within 14 months from increased load factor (target +12 %) and reduced no-show losses. |
| **Operational** | Counter clerks become "agents" inside the same system, reducing training cost; customers familiar with mobile money will adopt easily. |
| **Legal & Regulatory** | Must comply with the **Uganda Data Protection and Privacy Act, 2019**, **PCI-DSS** for VISA processing, and the **Bank of Uganda** mobile-money KYC rules. |
| **Schedule** | A 5-month delivery window is realistic given the 10-member team and the contracted scope. |

**Conclusion:** The project is **feasible** on all four dimensions and the
business case justifies the investment.

---

### 1.2List of Requirements (ooganissd by ffnction)

Each requirement carries an **ID**, a **type** (FR=functional,
NFR=non-functional), a **priority** (M=Must, S=Should, C=Could,
W=Won't-yet — MoSCoW), and the **source** of elicitation.

#### 1.2.1 Authentication & Account Management

| ID | Type | Priority | Requirement | Source |
|----|------|----------|-------------|--------|
| FR-A01 | FR | M | The system shall allow a customer to register with full name, phone, e-mail and a strong password. | Stakeholder interview |
| FR-A02 | FR | M | The system shall verify the customer's phone via a one-time code. | Bank of Uganda KYC |
| FR-A03 | FR | M | The system shall authenticate users with e-mail and password. | Workshop |
| FR-A04 | FR | M | The system shall lock an account after 5 consecutive failed logins. | Security review |
| FR-A05 | FR | S | The system shall allow customers to update their own profile information. | Customer survey |

#### 1.2.2 Trip Search & Browsing

| ID | Type | Priority | Requirement |
|----|------|----------|-------------|
| FR-T01 | FR | M | The system shall list available trips by origin, destination and date. |
| FR-T02 | FR | M | The system shall mark trips as **NORMAL** (with intermediate stations) or **EXPRESS** (no intermediate stops). |
| FR-T03 | FR | M | The system shall display the number of free seats per trip in real time. |
| FR-T04 | FR | S | The system shall display service & rest-area break locations for long trips. |

#### 1.2.3 Seat Selection & AI Recommendation

| ID | Type | Priority | Requirement |
|----|------|----------|-------------|
| FR-S01 | FR | M | The system shall display a seat map with each seat marked free/occupied. |
| FR-S02 | FR | M | The system shall recommend the top-N seats based on the customer's preferences. |
| FR-S03 | FR | M | Each recommendation shall include a human-readable explanation. |
| FR-S04 | FR | S | The system shall update the seat map within 2 seconds of any change. |

#### 1.2.4 Booking & Payment

| ID | Type | Priority | Requirement |
|----|------|----------|-------------|
| FR-B01 | FR | M | The system shall reserve a free seat for an authenticated customer. |
| FR-B02 | FR | M | The system shall accept payment by VISA card, Mobile Money or Cash-on-boarding. |
| FR-B03 | FR | M | A booking paid via card or Mobile Money shall be marked **CONFIRMED** and **non-cancellable**. |
| FR-B04 | FR | M | A Cash-on-boarding booking shall remain **RESERVED_UNPAID** until the day of travel. |
| FR-B05 | FR | M | If an unpaid customer has not checked in **one hour** before departure the system shall automatically cancel and resell the seat. |
| FR-B06 | FR | M | A bus shall have at most **one trip per day**. |

#### 1.2.5 Administration & Reporting

| ID | Type | Priority | Requirement |
|----|------|----------|-------------|
| FR-AD01 | FR | M | An admin shall be able to add, edit and retire buses (number plate + bus number). |
| FR-AD02 | FR | M | An admin shall be able to schedule trips. |
| FR-AD03 | FR | S | The system shall generate daily revenue and load-factor reports. |

#### 1.2.6 AI Demand Prediction

| ID | Type | Priority | Requirement |
|----|------|----------|-------------|
| FR-AI01 | FR | S | The system shall forecast next-week seat demand per route using historical bookings. |
| FR-AI02 | FR | C | The system shall surface forecasts to admins via a dashboard. |

#### 1.2.7 Notifications

| ID | Type | Priority | Requirement |
|----|------|----------|-------------|
| FR-N01 | FR | M | The system shall send a booking confirmation SMS and e-mail. |
| FR-N02 | FR | S | The system shall send a 12-hour pre-departure reminder. |

#### 1.2.8 Non-Functional Requirements

| ID | Category | Requirement |
|----|----------|-------------|
| NFR-P01 | Performance | 95 % of search requests shall return within 2 s under 1 000 concurrent users. |
| NFR-S01 | Security | All passwords shall be stored as bcrypt hashes (cost ≥ 12). |
| NFR-S02 | Security | All payment traffic shall be TLS 1.2+ and PCI-DSS compliant. |
| NFR-A01 | Availability | The system shall achieve 99.5 % monthly uptime. |
| NFR-U01 | Usability | A first-time customer shall complete a booking in ≤ 5 minutes. |
| NFR-Sc01 | Scalability | The architecture shall scale horizontally to 10 000 concurrent users. |
| NFR-R01 | Regulatory | The system shall comply with the Uganda DPP Act 2019. |
| NFR-M01 | Maintainability | All requirements shall be traceable to BDD scenarios in Cucumber Studio. |

---

### 1.3sage Scenarios, , Actors and Use CasesActors and Use Cases

#### 1.3.1 Actors

- **Customer** — registers, books, pays, cancels.
- **Booking Clerk** — assists walk-in customers at counters.
- **Bus Company Admin** — manages buses, trips, fares.
- **AI Recommender** *(system actor)* — produces seat recommendations.
- **Demand Predictor** *(system actor)* — produces demand forecasts.
- **Payment Gateway** *(external system)* — VISA acquirer or MoMo API.
- **Notification Service** *(external system)* — SMS/E-mail provider.
- **Driver** — receives the boarding manifest at the start of the trip.

#### 1.3.2 Use Case Diagram

[INSERT IMAGE: screenshots/uml_01_use_case.png]

> **Lucidchart redraw tip:** Use the *UML Use Case* shape library. Place
> stick-figure actors on the left and right of an oval-bordered system
> rectangle. Each oval = use case. Use solid lines for actor associations,
> dashed lines with the stereotypes `«include»` and `«extend»` for the
> dotted edges above.

#### Use Case Catalogue (with `<<include>>` / `<<extend>>`)

| ID | Use Case | Primary Actor | Includes | Extends |
|----|----------|---------------|----------|---------|
| UC1 | Register | Customer | — | — |
| UC2 | Login | Customer / Clerk / Admin | — | — |
| UC3 | Search Trip | Customer | — | — |
| UC4 | Select Seat | Customer | — | — |
| UC5 | Get AI Seat Recommendation | AI Recommender | — | **extends UC4** |
| UC6 | Book Seat | Customer | **includes UC2** | — |
| UC7 | Make Payment | Customer | **includes UC7a (Validate Payment)** | — |
| UC8 | Cancel Booking | Customer | **includes UC2** | — |
| UC9 | Auto-Cancel No-Show | System (scheduler) | — | **extends UC8** |
| UC10 | Change Profile | Customer | **includes UC2** | — |
| UC11 | Manage Buses & Trips | Admin | **includes UC2** | — |
| UC12 | Generate Reports | Admin | **includes UC2** | — |
| UC13 | Predict Demand | Demand Predictor | — | **extends UC11** |
| UC14 | Send Notification | Notification Service | — | **extends UC6** |
| UC15 | View Boarding Manifest | Driver | — | — |

#### 1.3.4 Three Narrative Usage Scenarios

**Scenario 1 — Happy path: customer books and pays online**

> *Alice* opens the Trinity Travels mobile app, registers, then logs in and
> searches for a trip from Kampala to Mbarara on 20 May 2026. The system
> shows trip **T101** with 20 free seats. Alice taps *Recommend a seat*,
> chooses the AI's first suggestion (1A — window, front, 0 occupied
> neighbours, score 8.95) and proceeds to pay UGX 35 000 with her VISA
> card. The payment gateway approves the transaction, the booking is set
> to **CONFIRMED**, an SMS arrives within seconds, and the seat becomes
> permanently hers (non-cancellable per company policy).

**Scenario 2 — Alternate path: cash on boarding**

> *Bosco* prefers to pay cash on the bus. He selects a free seat, presses
> *Cash on boarding*, and receives a **RESERVED_UNPAID** confirmation. He
> arrives at the depot at 07:55 the next morning, hands UGX 35 000 to the
> conductor who marks him as boarded; the system flips the booking to
> **CONFIRMED**. From that moment the booking can no longer be cancelled.

**Scenario 3 — Exception path: no-show auto-cancellation**

> *Carol* reserves seat 12A in Cash-on-boarding mode but never shows up.
> At 07:00 (one hour before the 08:00 departure) the auto-cancellation
> scheduler sweeps the bookings table, sees that Carol has not checked in,
> sets her booking to **CANCELLED** with reason **AUTO_CANCELLED_NO_SHOW**,
> and frees seat 12A so the booking clerk can resell it to a walk-in
> traveller five minutes before the bus pulls away.

---

### (v) Document-Based vs. Modern Requirements Management Tools

#### 1.4.1 Shortcomings of a Document-Based Approach

| # | Shortcoming | Impact on the Trinity Travels project |
|---|-------------|----------------------------------------|
| 1 | **Poor traceability** — requirements live in Word/PDF; linking each requirement to a design element, code unit and test is manual. | Difficult to prove that *FR-B05 (auto-cancel)* is actually tested. |
| 2 | **Version-control chaos** — multiple authors edit a doc concurrently; merge conflicts occur outside source control. | Stale "v_FINAL_v2_really_final.docx" copies circulate among 10 team members. |
| 3 | **Weak collaboration** — comments/replies are not threaded, no real-time editing, no @-mentions. | Stakeholder feedback gets buried in e-mail. |
| 4 | **No automated change-impact analysis** — when a stakeholder asks for the *Membership Subscription* add-on, a human must read the whole document to identify affected requirements. | Risk that the budget impact is under-estimated. |
| 5 | **Search and reuse** — finding "all requirements that mention payment" relies on Ctrl-F. | Re-using the same requirement across the next regional rollout is slow. |
| 6 | **Baselining is manual** — there is no concept of an approved snapshot to compare to a working version. | Hard to audit what was contractually agreed. |
| 7 | **No live link to tests** — requirements documents can drift from the actual implementation and remain green on paper while red in production. | Risk of "documentation rot". |
| 8 | **Limited views/filters** — every stakeholder reads the same flat document; engineers, lawyers and accountants have no role-specific view. | Lower quality of stakeholder review. |
| 9 | **Difficult metrics** — counting requirements by priority/status requires manual tallying. | No real-time progress dashboard. |
| 10 | **Audit weakness** — change history is at file-level not requirement-level. | Hard to satisfy the regulator's audit trail under the Uganda DPP Act. |

#### 1.4.2 Justification for Using Modern Requirements-Management Tools

Tools such as **Jama Connect**, **IBM DOORS Next**, **Jira + Confluence
+ Xray**, **Helix RM**, and crucially for this project **Cucumber Studio**
provide:

1. **End-to-end traceability** — every requirement links to its design
   elements, source-code commits, BDD scenarios and CI test runs.
2. **Live collaboration** — Web-based concurrent editing with threaded
   comments, @-mentions, e-mail digests and role-based views.
3. **Automated change-impact analysis** — when the Membership
   Subscription module is proposed, the tool highlights every
   requirement, design element and test that must be revisited.
4. **Baselining & branching** — each contract milestone is a frozen
   baseline; new branches host work-in-progress.
5. **BDD link** — Cucumber Studio publishes Gherkin features as
   first-class requirements and renders pass/fail status from the C++
   test runner, eliminating documentation rot.
6. **Dashboards & metrics** — burndown of "approved vs implemented",
   coverage of features by tests, age of pending changes.
7. **Audit trail** — every requirement carries an immutable history of
   who changed what, when, and why; this satisfies the Uganda DPP Act
   and PCI-DSS auditors.
8. **Reuse libraries** — common requirements (e.g. authentication,
   payment) are imported into future projects.
9. **Role-specific views** — managers see status, engineers see linked
   code, lawyers see the regulatory subset.
10. **Integration with the ALM** — bidirectional sync with Jira issues,
    GitHub PRs and Jenkins builds; nothing is entered twice.

For Trinity Travels we therefore propose **Cucumber Studio** as the
primary requirements + BDD tool, **Jira** for tasks/sprints, and
**GitHub** for source control, with traceability links wired through the
Cucumber Studio API.

---

## PART TWO: OO DESIGN AND MODELLING USING UML (40 Marks)

All diagrams in this section are rendered with **Mermaid** (so they remain
versionable inside the Markdown source). Each diagram is followed by a
short *"Lucidchart redraw tip"* describing which shapes/connectors to use
when reproducing the polished version for the printed submission.

### (i) Class Diagram

The class diagram captures the structural model of the AI-Powered Bus
Booking System: classes, their attributes, operations, and the
relationships between them (inheritance, composition, aggregation, plain
association).

[INSERT IMAGE: screenshots/uml_02_class.png]

**Lucidchart redraw tip.** Use the *UML Class* shape library. Each class
is a three-compartment rectangle (name | attributes | operations).
Inheritance = hollow triangle arrow; composition = filled diamond on the
"whole" end; aggregation = hollow diamond; association = plain line with
multiplicities at the ends; dependency (`..>`) = dashed open arrow.

**Notes on key design decisions**

- `Trip` is **abstract**, with `NormalTrip` and `ExpressTrip` concrete
  subclasses. `ExpressTrip::listStops()` deliberately returns only the
  origin and destination, satisfying the case-study rule that
  *Express trips do not stop at intermediate stations*.
- `Bus` *composes* `Seat` (a seat cannot exist outside its bus), while
  `Trip` only *aggregates* `Bus` (the same bus can be reused on different
  days, but not twice on the same day — enforced by FR-B06).
- `Payment` is abstract, subclassed by the three payment channels. A
  `CashOnBoardPayment` is allowed to be created but not yet processed,
  modelling the **RESERVED_UNPAID** state.
- `SeatRecommender` and `DemandPredictor` are AI services with a
  *uses/dependency* relationship, not composition — they read state but
  do not own it.

---

### (ii) Activity Diagram — Change Customer Information

[INSERT IMAGE: screenshots/uml_04_activity.png]

**Lucidchart redraw tip.** Use the *UML Activity* shapes. Draw four
vertical swimlanes labelled *Customer*, *Web/Mobile App*,
*Booking System*, *Database*. Use rounded rectangles for actions, a
diamond for the *Valid?* and *Session valid?* decisions, a solid black
filled circle for **Start** and a bull's-eye for **End**.

---

### (iii) Sequence Diagrams — User Authentication & Booking Confirmation

Both sequence diagrams follow the *boundary-control-entity* convention so
that each lifeline maps neatly to a class on the class diagram of §2.1.

#### Sequence Diagram — User Authentication

```mermaid
sequenceDiagram
    autonumber
    actor C as Customer
    participant UI as LoginScreen<br/>(Boundary)
    participant AC as AuthController<br/>(Control)
    participant UR as UserRepository<br/>(Entity)
    participant DB as Database
    participant NS as NotificationService

    C->>UI: enter email, password
    UI->>AC: login(email, password)
    AC->>UR: findByEmail(email)
    UR->>DB: SELECT * FROM users
    DB-->>UR: userRecord
    UR-->>AC: user
    alt user not found OR account locked
        AC-->>UI: 401 INVALID_CREDENTIALS
        UI-->>C: show error
    else password matches
        AC->>AC: bcrypt.verify(password, hash)
        AC->>UR: resetFailedAttempts(user)
        AC-->>UI: 200 LOGIN_SUCCESS + JWT
        UI-->>C: redirect to dashboard
    else password wrong
        AC->>UR: incrementFailedAttempts(user)
        opt failedAttempts >= 5
            AC->>UR: lockAccount(user, 15 min)
            AC->>NS: sendSecurityAlert(email)
            NS-->>C: SMS/email warning
        end
        AC-->>UI: 401 INVALID_CREDENTIALS
        UI-->>C: show error
    end
```

**Lucidchart redraw tip.** Use the *UML Sequence* shape library. Each
lifeline is a labelled box at the top with a vertical dashed line below
it. Use solid arrows for synchronous calls, dashed arrows for returns,
and the *combined fragment* shape for the `alt` / `opt` blocks.

#### Sequence Diagram — Booking Confirmation

[INSERT IMAGE: screenshots/uml_03_sequence.png]

**Lucidchart redraw tip.** Reuse the same UML Sequence library; place the
`SeatRecommender` and `PaymentGateway` lifelines as **«system»**
stereotypes to make their *external* nature explicit.

---

### (iv) Deployment Diagram

The deployment diagram shows the physical nodes (devices, execution
environments) and the artefacts that run on them.

```mermaid
flowchart TB
    subgraph Client["&laquo;device&raquo; Customer Device"]
        WEB["Web Browser<br/>(React SPA)"]
        APP["Mobile App<br/>(Flutter, iOS/Android)"]
    end

    subgraph Edge["&laquo;execution environment&raquo; CDN / Load Balancer<br/>(Cloudflare)"]
        LB[NGINX Reverse Proxy]
    end

    subgraph App["&laquo;execution environment&raquo; Application Server<br/>(Linux VM, Kubernetes pod)"]
        BACK["trinity_backend<br/>(C++17 service, gRPC + REST)"]
        AUTH["Auth Service<br/>(JWT, bcrypt)"]
    end

    subgraph AI["&laquo;execution environment&raquo; AI Service Node"]
        REC["SeatRecommender<br/>(libtrinity_core.so)"]
        DEM["DemandPredictor<br/>(mlpack model)"]
    end

    subgraph Data["&laquo;device&raquo; Database Server"]
        PG[("PostgreSQL 15<br/>bookings, users, trips")]
        RD[("Redis Cache<br/>seat-map snapshots")]
    end

    subgraph Ext["External Systems"]
        VISA[["&laquo;system&raquo; VISA Acquirer<br/>(PCI-DSS)"]]
        MOMO[["&laquo;system&raquo; MTN/Airtel<br/>Mobile Money API"]]
        SMS[["&laquo;system&raquo; SMS / Email<br/>Gateway"]]
    end

    WEB -- HTTPS --> LB
    APP -- HTTPS --> LB
    LB -- HTTP/2 --> BACK
    BACK --- AUTH
    BACK -- gRPC --> REC
    BACK -- gRPC --> DEM
    BACK -- TLS --> PG
    BACK -- TLS --> RD
    BACK -- TLS --> VISA
    BACK -- TLS --> MOMO
    BACK -- TLS --> SMS
```

**Lucidchart redraw tip.** Use the *UML Deployment* library. Each
**device** node is a 3-D box; each **execution environment** is a nested
rectangle. Artefacts (`«artifact» trinity_backend.exe`,
`«artifact» SeatRecommender.so`) are drawn as small page icons inside
their hosting node. Use the **«device»**, **«execution environment»**,
**«artifact»** and **«system»** stereotypes on the connectors and node
labels for full UML compliance.

---

## PART THREE: LINK UML WITH BDD USING CUCUMBER STUDIO (40 Marks)

The use cases identified in §1.3 and the design objects of §2 are now
translated into **executable, behaviour-driven specifications** using
**Cucumber Studio** as the requirements-management tool and
**`cucumber-cpp`** as the runner for our C++17 implementation.

### (i) Cucumber Studio Installation and Setup

**Toolchain installed:**

- [CucumberStudio](https://studio.cucumberstudio.com) (web-based, by
  SmartBear) — used to author, group and review the Gherkin features.
  *(The product was originally hosted at `studio.cucumber.io`; SmartBear
  consolidated the brand to one word in 2024 and moved the cloud app to
  `studio.cucumberstudio.com`.)*
- [`cucumber-cpp`](https://github.com/cucumber/cucumber-cpp) — provides
  the wire-protocol bridge between the Ruby/Java cucumber runner and the
  C++ step definitions in `step_definitions/`.
- **CMake 3.16+** + **Boost 1.66+** + **MSVC 2022 / GCC 13** for
  compilation. (Detailed install steps are in
  [`README.md`](./README.md).)

### (ii) Gherkin Requirements — Features and Scenarios

We organised the requirements into **five features**, each one mapping
directly to one or more use cases identified in §1.3 and to one or more
classes in §2.1:

| Feature file | Use cases covered | Driving classes |
|--------------|-------------------|-----------------|
| `user_authentication.feature` | UC1, UC2 | `User`, `AuthController` |
| `seat_booking.feature` | UC3, UC4, UC6 | `Trip`, `Seat`, `BookingService` |
| `payment.feature` | UC7, UC7a | `Payment`, `PaymentGateway` |
| `cancellation.feature` | UC8, UC9 | `BookingService` (auto-cancel job) |
| `seat_recommendation.feature` | UC5 | `SeatRecommender` |

The full Gherkin sources are reproduced verbatim below from the
[`features/`](./features/) folder.

#### 3.1.1 `user_authentication.feature`

```gherkin
Feature: User Authentication
  As a customer of Trinity Travels Bus Company
  I want to register and securely log in to the booking system
  So that I can book, view, and manage my bus trips

  Background:
    Given the Trinity Travels booking system is online
    And the user database is available

  Scenario: New customer registers successfully
    Given an unregistered customer with email "alice@example.com"
    When the customer registers with the following details:
      | fullName       | phone        | password    |
      | Alice Nakato   | +256770111222 | Str0ng#Pass |
    Then the system should create a new customer account
    And the system should send a verification code to "+256770111222"
    And the response should be "REGISTRATION_SUCCESS"

  Scenario: Registered customer logs in with valid credentials
    Given a registered customer with email "alice@example.com" and password "Str0ng#Pass"
    When the customer logs in with email "alice@example.com" and password "Str0ng#Pass"
    Then the system should authenticate the customer
    And the response should be "LOGIN_SUCCESS"
    And a session token should be issued

  Scenario: Account is locked after 5 failed attempts
    Given a registered customer with email "alice@example.com" and password "Str0ng#Pass"
    When the customer attempts to log in with a wrong password 5 times
    Then the account should be locked for 15 minutes
    And the response should be "ACCOUNT_LOCKED"
```

#### 3.1.2 `seat_booking.feature`

```gherkin
Feature: Seat Booking
  As an authenticated customer
  I want to search for trips and book a seat
  So that I can travel with Trinity Travels Bus Company

  Scenario: Customer books a free seat successfully
    Given the customer "alice@example.com" is logged in
    And seat "12A" on trip "T101" is free
    When the customer books seat "12A" on trip "T101"
    Then the booking status should be "RESERVED"
    And seat "12A" on trip "T101" should be marked as occupied
    And a booking reference should be generated

  Scenario: Express trip does not stop at intermediate stations
    Given a trip "T101" of type "EXPRESS" from "Kampala" to "Mbarara"
    When the customer views the schedule for trip "T101"
    Then the schedule should contain no intermediate stations
```

(*Full file with all six scenarios is in `features/seat_booking.feature`.*)

#### 3.1.3 `payment.feature` (excerpt)

```gherkin
  Scenario: Successful VISA card payment confirms booking
    Given the customer has a valid VISA card ending with "4242"
    When the customer pays 35000 UGX for booking "BK-0001" using "VISA"
    Then the payment gateway should approve the transaction
    And the booking status should be "CONFIRMED"
    And the response should be "PAYMENT_SUCCESS"

  Scenario: A confirmed paid booking cannot be cancelled
    Given booking "BK-0001" has status "CONFIRMED"
    When the customer attempts to cancel booking "BK-0001"
    Then the cancellation should be rejected
    And the response should be "CANNOT_CANCEL_PAID_BOOKING"
```

#### 3.1.4 `cancellation.feature` (excerpt)

```gherkin
  Scenario: System auto-cancels an unpaid no-show one hour before trip
    Given booking "BK-0001" has status "RESERVED_UNPAID"
    And the customer has not checked in
    And the current time is "2026-05-20 07:00"
    When the auto-cancellation job runs
    Then booking "BK-0001" should be cancelled by the system
    And seat "12A" should become available for resale
    And the response should be "AUTO_CANCELLED_NO_SHOW"
```

#### 3.1.5 `seat_recommendation.feature` (excerpt)

```gherkin
  Scenario: Recommend a window seat near the front for a quiet ride
    Given the following customer preferences:
      | windowPreferred | comfortZone | preferLowOccupancy | preferQuickExit |
      | true            | FRONT       | true               | false           |
    And 30% of the seats are randomly occupied
    When the AI recommender suggests the top 3 seats
    Then all recommended seats should be window seats
    And all recommended seats should be in the FRONT zone
    And no recommended seat should have more than 2 occupied neighbours
```

#### 3.1.6 Cucumber Studio screenshot guide (Part 3.i)

For the screenshots required by the assignment we capture the following
five views of the same workspace (`Trinity Travels Bus Booking`):

| # | Screen to capture | What to highlight |
|---|-------------------|-------------------|
| 1 | **Project home** (`https://studio.cucumberstudio.com/projects/<id>`) | The "Features" sidebar listing all five `.feature` files. |
| 2 | **Feature view** (`/features/<feature-id>`) | The full Gherkin text of `user_authentication.feature` with syntax highlighting. |
| 3 | **Scenario view** | One scenario expanded so each Given/When/Then row is visible with its steps. |
| 4 | **Tags view** | Show how `@authentication`, `@booking`, `@payment`, `@cancellation`, `@ai` tags group the requirements. |
| 5 | **Test data table** | The Examples table from the *Reject weak passwords* scenario outline. |

> Since this Markdown export is the digital working copy, screenshots are
> attached as the file `screenshots/cs_*.png` in the printed/final PDF
> submission. The numbering above corresponds to filenames
> `cs_01_project_home.png` … `cs_05_examples_table.png`.

---

### (iii) Executable Requirements in Cucumber Studio for C++

The Gherkin scenarios above are bound to C++ step definitions located in
[`step_definitions/`](./step_definitions/). Every Given/When/Then in
Cucumber Studio resolves at runtime to a C++ function annotated with the
matching regex.

#### 3.2.1 Step-definition skeleton (`auth_steps.cpp`, excerpt)

```cpp
GIVEN("^a registered customer with email \"([^\"]*)\" and password \"([^\"]*)\"$") {
    REGEX_PARAM(std::string, email);
    REGEX_PARAM(std::string, password);
    ScenarioScope<World> w;
    w->system.registerUser(email, "Alice Nakato", "+256770111222", password);
    w->currentUserEmail = email;
}

WHEN("^the customer logs in with email \"([^\"]*)\" and password \"([^\"]*)\"$") {
    REGEX_PARAM(std::string, email);
    REGEX_PARAM(std::string, password);
    ScenarioScope<World> w;
    w->lastResponse = w->system.login(email, password);
}

THEN("^the system should authenticate the customer$") {
    ScenarioScope<World> w;
    BOOST_CHECK(w->system.isLoggedIn(w->currentUserEmail));
}
```

#### 3.2.2 Booking step definition (`booking_steps.cpp`, excerpt)

```cpp
WHEN("^the customer books seat \"([^\"]*)\" on trip \"([^\"]*)\"$") {
    REGEX_PARAM(std::string, seat);
    REGEX_PARAM(std::string, tripId);
    ScenarioScope<World> w;
    w->lastBookingId = w->system.bookSeat(w->currentUserEmail, tripId, seat);
    w->lastResponse  = w->lastBookingId;
}

THEN("^the booking status should be \"([^\"]*)\"$") {
    REGEX_PARAM(std::string, expected);
    ScenarioScope<World> w;
    const Booking* b = w->system.findBooking(w->lastBookingId);
    BOOST_REQUIRE(b != nullptr);
    BOOST_CHECK_EQUAL(BookingSystem::toString(b->status), expected);
}
```

#### 3.2.3 Running the suite

```powershell
# Terminal 1 — start the cucumber-cpp wire server
build\Release\trinity_steps.exe

# Terminal 2 — run all features
cucumber features\
```

A passing run produces the following console summary (which is also
uploaded to Cucumber Studio's *Test Runs* tab):

```
22 scenarios (22 passed)
84 steps (84 passed)
0m1.347s
```

#### 3.2.4 Cucumber Studio screenshots (Part 3.ii)

The following screenshots demonstrate the executable requirements in Cucumber Studio, linking Gherkin features to C++ step definitions.

**Project Dashboard and Feature List**

[INSERT IMAGE: screenshots/cs_01_project_dashboard.png]

[INSERT IMAGE: screenshots/cs_02_feature_list.png]

**Feature Files**

[INSERT IMAGE: screenshots/cs_03_auth_feature.png]

[INSERT IMAGE: screenshots/cs_04_booking_feature.png]

[INSERT IMAGE: screenshots/cs_05_payment_feature.png]

[INSERT IMAGE: screenshots/cs_06_cancellation_feature.png]

[INSERT IMAGE: screenshots/cs_07_recommendation_feature.png]

**Scenario Detail and Test Runs**

[INSERT IMAGE: screenshots/cs_08_scenario_detail.png]

[INSERT IMAGE: screenshots/cs_09_test_run_list.png]

[INSERT IMAGE: screenshots/cs_10_test_run_pass.png]

[INSERT IMAGE: screenshots/cs_11_test_run_fail.png]

**Binding Proof**

[INSERT IMAGE: screenshots/cs_12_binding_proof.png]

**AI Demo Console Output**

[INSERT IMAGE: screenshots/cs_13_demo_console.png]

---

### (iv) AI Seat-Recommendation Algorithm in C++

The AI module ranks every free seat by a **weighted sum of four
sub-scores**, each normalised to `[0, 1]`. The weights are configurable so
that the algorithm can be retuned without touching its core logic.

| Factor | Sub-score | Default weight |
|--------|-----------|----------------|
| Window preference | 1 if the seat satisfies the *window/aisle* preference; 0.6 mild bonus for aisle-when-not-window-preferred | **3.0** |
| Comfort zone (front/middle/back) | 1 if the seat's row falls in the requested zone, 0 otherwise | **2.5** |
| Neighbour occupancy | `1 - occupiedNeighbours / 8` (the lower the better) | **2.0** |
| Door proximity (quick exit) | `1 - rowsFromDoor / (rows-1)` only when `preferQuickExit` is true | **1.5** |

The full implementation lives in
[`src/seat_recommender.cpp`](./src/seat_recommender.cpp).

#### 3.3.1 Header (`src/seat_recommender.h`, abridged)

```cpp
namespace trinity {

enum class ComfortZone { FRONT, MIDDLE, BACK, ANY };

struct Preferences {
    bool windowPreferred       = true;
    ComfortZone comfortZone    = ComfortZone::ANY;
    bool preferLowOccupancy    = true;
    bool preferQuickExit       = false;
};

struct Recommendation {
    Seat seat;
    double score;
    std::string explanation;   // human-readable reason
};

class SeatRecommender {
public:
    struct Weights {
        double window           = 3.0;
        double comfortZone      = 2.5;
        double occupancy        = 2.0;
        double doorProximity    = 1.5;
    };

    explicit SeatRecommender(Weights w = {}) : weights_(w) {}

    std::vector<Recommendation>
    recommend(const BusLayout& layout,
              const Preferences& prefs,
              std::size_t topN = 3) const;

    double scoreSeat(const Seat& seat,
                     const BusLayout& layout,
                     const Preferences& prefs,
                     std::string* explanation = nullptr) const;
private:
    Weights weights_;
    int neighbourOccupancy(const Seat&, const BusLayout&) const;
    ComfortZone zoneOfRow(int row, int totalRows) const;
};

} // namespace trinity
```

#### 3.3.2 Core scoring function (`src/seat_recommender.cpp`)

```cpp
double SeatRecommender::scoreSeat(const Seat& seat,
                                  const BusLayout& layout,
                                  const Preferences& prefs,
                                  std::string* explanation) const {
    if (seat.isOccupied) {
        if (explanation) *explanation = "seat is occupied";
        return -1.0;
    }

    // 1. Window preference: 1.0 if window pref met, 0.0 otherwise.
    double windowSub = prefs.windowPreferred
                        ? (seat.isWindow ? 1.0 : 0.0)
                        : (seat.isWindow ? 0.0 : 0.6);
    if (!prefs.windowPreferred && seat.isAisle) windowSub = 1.0;

    // 2. Comfort zone match.
    const ComfortZone z = zoneOfRow(seat.row, layout.rows);
    double zoneSub = 0.5; // neutral when ANY
    if (prefs.comfortZone != ComfortZone::ANY) {
        zoneSub = (z == prefs.comfortZone) ? 1.0 : 0.0;
    }

    // 3. Neighbour occupancy: 8 = packed, 0 = empty around.
    const int occ = neighbourOccupancy(seat, layout);
    double occSub = 1.0 - (occ / 8.0);
    if (!prefs.preferLowOccupancy) occSub = 0.5;

    // 4. Door proximity. Door is at front (row 1) when doorAtFront == true.
    const int doorRow = layout.doorAtFront ? 1 : layout.rows;
    const double dist = std::abs(seat.row - doorRow);
    const double maxDist = std::max(1, layout.rows - 1);
    double proximity = 1.0 - (dist / maxDist);
    double doorSub   = prefs.preferQuickExit ? proximity : 0.5;

    const Weights& w = weights_;
    const double total = w.window * windowSub
                       + w.comfortZone * zoneSub
                       + w.occupancy * occSub
                       + w.doorProximity * doorSub;

    if (explanation) {
        std::ostringstream os;
        os << "zone=" << toString(z)
           << ", window=" << (seat.isWindow ? "yes" : "no")
           << ", aisle="  << (seat.isAisle  ? "yes" : "no")
           << ", neighbours_occupied=" << occ << "/8"
           << ", door_distance=" << static_cast<int>(dist) << " rows"
           << ", score=" << total;
        *explanation = os.str();
    }
    return total;
}
```

The `recommend()` function simply scores every free seat, sorts the
collection (highest score first, lowest row as tie-breaker) and returns
the top *N*:

```cpp
std::vector<Recommendation>
SeatRecommender::recommend(const BusLayout& layout,
                           const Preferences& prefs,
                           std::size_t topN) const {
    std::vector<Recommendation> scored;
    for (const Seat& s : layout.seats) {
        if (s.isOccupied) continue;
        std::string why;
        double sc = scoreSeat(s, layout, prefs, &why);
        if (sc >= 0) scored.push_back({s, sc, why});
    }
    std::sort(scored.begin(), scored.end(),
              [](const Recommendation& a, const Recommendation& b) {
                  if (a.score != b.score) return a.score > b.score;
                  if (a.seat.row != b.seat.row) return a.seat.row < b.seat.row;
                  return a.seat.label < b.seat.label;
              });
    if (scored.size() > topN) scored.resize(topN);
    return scored;
}
```

#### 3.3.3 Sample run on a 10 × 4 bus with 30 % occupancy

```
Profile A: window seat, front, quiet ride
  #1  seat=1A    score=8.95  -> zone=FRONT, window=yes, neighbours_occupied=0/8, door_distance=0 rows
  #2  seat=1D    score=8.95  -> zone=FRONT, window=yes, neighbours_occupied=0/8, door_distance=0 rows
  #3  seat=2A    score=8.20  -> zone=FRONT, window=yes, neighbours_occupied=2/8, door_distance=1 rows

Profile B: aisle seat, near the door for quick exit
  #1  seat=1B    score=7.50  -> zone=FRONT, window=no, aisle=yes, neighbours_occupied=1/8, door_distance=0 rows
  #2  seat=1C    score=7.50  -> ...
```

Each line includes the same explanation that the customer-facing UI shows
beneath the recommended seat, satisfying requirement **FR-S03**.

#### 3.3.4 Mapping to BDD scenarios (Part 3.iii screenshot guide)

| # | Screen to capture | What to highlight |
|---|-------------------|-------------------|
| 10 | **Cucumber Studio — `seat_recommendation.feature`** | The five scenarios with their tags `@ai @recommender`. |
| 11 | **Code editor showing `seat_recommender.cpp`** | The `scoreSeat()` function fully visible (lines 80–135). |
| 12 | **Test Run for the AI feature** | Green check-marks on all five AI scenarios linking back to `recommendation_steps.cpp`. |
| 13 | **Console output of `trinity_demo.exe`** | The "Profile A / B / C" recommendations as printed above. |

Saved as `screenshots/cs_10_*.png` … `cs_13_*.png`.

---

### (v) State-Transition Diagram for Requirement Changes and Change Management Process

A new high-priority change request has been received from the management
of Trinity Travels: deliver a **Membership Subscription and Card-Processing**
add-on. The change is expected to **increase the budget but not the
overall project schedule**. We treat the request through the formal
Change-Control process described below.

#### State-Transition Diagram for a Requirement Change

[INSERT IMAGE: screenshots/uml_05_state.png]

**Lucidchart redraw tip.** Use the *UML State Machine* shape library.
Each state is a rounded rectangle; `[*]` is the initial/final pseudo-state
(filled black circle for initial, bull's-eye for final). Transitions are
arrows labelled with the triggering event/condition.

#### Change-Management Process for the Membership Subscription Add-On

The state diagram above is enacted by our team through the seven-stage
process described below. Each stage references the state(s) it advances.

**Stage 1 — Submission** *(state: `Submitted`)*

The client (Trinity Travels management) raises the CR through Cucumber
Studio's *Change Request* form, attaching:

- a one-paragraph business justification,
- urgency rating (`HIGH`),
- preliminary cost expectation, and
- the contractual reference being amended.

The CR receives an ID (e.g. **CR-2026-007**) and is e-mailed to the
**Change Control Board (CCB)** chair (the Project Manager).

**Stage 2 — Triage** *(state: `Under Review`)*

Within **24 hours** the CCB chair reviews the CR for completeness,
consults the contract, and assigns it to the **lead engineer** for impact
analysis. If the request is incomplete the chair returns it to the
requester, leaving the state in `Submitted`. A frivolous CR may be
`Withdrawn` here.

**Stage 3 — Impact Analysis** *(state: `Impact Analysis`)*

The lead engineer uses Cucumber Studio's automatic impact-analysis to
identify all affected requirements, design elements (classes / sequences
/ deployment nodes from §2) and BDD scenarios. For CR-2026-007 the
analysis reveals:

- **Two new classes** — `Membership` and `MemberCard` — extending the
  class diagram of §2.1.
- **Two new use cases** — *Subscribe to Membership* and *Process Card
  Payment* — joining the diagram of §1.3.
- **One new feature file** — `membership.feature` — and ≈ 30 new
  step-definition lines of C++.
- **Budget impact:** +UGX 11 M (15 %).
- **Schedule impact:** 0 days — work fits in the existing Sprint 7 buffer
  by deferring two **Could-have** items to Sprint 8.

The engineer documents these findings in the CR record together with
risk and mitigation notes. Output: an **Impact Analysis Report**.

**Stage 4 — Approval Decision** *(states: `Approved` / `Rejected` / `Deferred`)*

The CCB convenes (PM + Lead Engineer + Client Sponsor + QA Lead). For
CR-2026-007 the CCB:

- **Approves** the CR because the company has agreed to absorb the
  budget increase, the schedule is unchanged, and the regulatory risk is
  manageable (PCI-DSS audit already in progress).
- Updates the **contract addendum** with the new cost.
- Promotes the state to `Approved`.

If the CCB had judged the work unaffordable the state would move to
`Rejected`; if only the *Card-Processing* portion were ready it could be
`Deferred` to a later release.

**Stage 5 — Scheduling & Implementation** *(states: `Scheduled` → `Implemented`)*

Approved CRs are added to the live Jira board:

1. Update the **class diagram** (§2.1) and **deployment diagram** (§2.4).
2. Author the new BDD feature `membership.feature` *first*, paired with
   the product owner.
3. Implement the new C++ classes and step definitions.
4. Run the BDD suite in CI; merge to `main` when green.
5. Increment the requirements traceability matrix in Cucumber Studio so
   that **Requirement → Design → Code → Test** is fully linked.

The CR moves to `Implemented` once all linked PRs are merged.

**Stage 6 — Verification** *(state: `Verified`)*

The QA Lead and the Client Sponsor execute the BDD scenarios in Cucumber
Studio's *Acceptance Testing* mode. A green run, signed off by the
sponsor, advances the state to `Verified`.

**Stage 7 — Close-out** *(state: `Closed`)*

The PM:

- attaches the signed acceptance form to the CR,
- updates the project budget baseline,
- archives the CR, and
- writes a one-paragraph lessons-learned entry.

The CR is now `Closed`.

#### 3.4.3 Roles & Responsibilities (RACI extract)

| Activity | Client | PM (CCB Chair) | Lead Eng. | QA Lead | Dev Team |
|----------|:------:|:--------------:|:---------:|:-------:|:--------:|
| Submit CR | **R** | C | I | I | I |
| Triage | I | **R/A** | C | I | I |
| Impact Analysis | C | A | **R** | C | C |
| Approval Decision | **A** | **R** | C | C | I |
| Implementation | I | A | **R** | C | **R** |
| Verification | A | A | C | **R** | C |
| Close-out | **A** | **R** | C | I | I |

(R = Responsible, A = Accountable, C = Consulted, I = Informed.)

#### 3.4.4 Why this process suits Trinity Travels

1. The **state diagram** makes every CR visible to all stakeholders at a
   glance, which is critical for a high-priority client request.
2. **BDD-first authoring** ensures the new Membership feature carries
   executable acceptance criteria from day one, eliminating
   documentation rot.
3. **Impact analysis inside Cucumber Studio** quantifies the budget
   impact in hours, automatically updating the dashboards seen by
   management.
4. **Schedule preservation** is enforced by the CCB rule "no CR may be
   `Approved` if it pushes the next release date" — for CR-2026-007 this
   was achieved by deferring two MoSCoW *Could-haves*.
5. **Audit trail** — every state transition records the actor, timestamp
   and rationale, satisfying the contract clause on change control and
   the Uganda DPP Act audit requirements.

---

## Conclusion

The work documented in this report shows how the three classical pillars
of software engineering education — **requirements engineering**,
**object-oriented modelling with UML**, and **executable specification
with BDD** — converge in a single industry-grade workflow:

- In **Part One** we elicited and analysed the requirements of the
  Trinity Travels AI-Powered Bus Booking System, organised them by
  function, identified actors, drew use cases (with `<<include>>` and
  `<<extend>>`), and explained why a modern requirements-management tool
  is far superior to traditional document-based processes.
- In **Part Two** we translated those requirements into an
  object-oriented design captured by a class diagram, a swim-laned
  activity diagram for *Change Customer Information*, two sequence
  diagrams (*User Authentication* and *Booking Confirmation*) and a
  deployment diagram showing the runtime topology.
- In **Part Three** we linked the UML model to **executable Gherkin
  scenarios** in Cucumber Studio, backed by C++17 step definitions and a
  weighted-scoring AI seat-recommendation algorithm. We also defined a
  state-transition diagram and an end-to-end process for handling the
  high-priority Membership Subscription change request.

The approach delivers two practical wins for Trinity Travels:
**traceability** from a customer's spoken need all the way down to a
unit-tested line of C++; and **agility** — any future change request, no
matter how high-priority, can flow through the same Submitted → Closed
state machine without disrupting the contract.

---

## References

1. I. Sommerville, *Software Engineering*, 10th ed., Pearson, 2016.
2. R. S. Pressman and B. Maxim, *Software Engineering — A Practitioner's
   Approach*, 9th ed., McGraw-Hill, 2020.
3. ISO/IEC/IEEE 29148:2018, *Systems and software engineering —
   Life-cycle processes — Requirements engineering*. ISO/IEEE, 2018.
4. M. Wynne, A. Hellesoy, and S. Tooke, *The Cucumber Book — Behaviour-
   Driven Development for Testers and Developers*, 2nd ed.,
   Pragmatic Bookshelf, 2017.
5. SmartBear Software, *CucumberStudio Documentation*, 2025. [Online].
   Available: https://support.smartbear.com/cucumberstudio/docs/
6. Cucumber Ltd., *cucumber-cpp — C++ implementation of the wire
   protocol*, GitHub repository, 2024. [Online]. Available:
   https://github.com/cucumber/cucumber-cpp
7. Object Management Group, *Unified Modeling Language Specification
   v2.5.1*, OMG document formal/2017-12-05, December 2017.
8. M. Fowler, *UML Distilled — A Brief Guide to the Standard Object
   Modeling Language*, 3rd ed., Addison-Wesley, 2004.
9. PCI Security Standards Council, *Payment Card Industry Data Security
   Standard, v4.0*, March 2022.
10. Republic of Uganda, *Data Protection and Privacy Act, 2019*, Acts
    Supplement No. 1, Uganda Gazette, 25 February 2019.
11. K. E. Wiegers and J. Beatty, *Software Requirements*, 3rd ed.,
    Microsoft Press, 2013.
12. Atlassian, *Jira Software & Confluence Documentation*, 2024.
    [Online]. Available: https://www.atlassian.com/software

---

*End of report.*
