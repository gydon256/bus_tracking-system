# Trinity Travels — AI-Powered Bus Booking System

Companion code repository for the **SCS 2204 Software Engineering** group assignment
(BITC Year 2, Semester 2, 2025/2026).

The full report is in [`REPORT.md`](REPORT.md).

## Project layout

```
aguti/
├── REPORT.md                         # 20-page report (Parts 1, 2, 3)
├── README.md                         # this file
├── CMakeLists.txt                    # build config (demo + optional BDD runner)
├── features/                         # Gherkin .feature files (Cucumber Studio)
│   ├── user_authentication.feature
│   ├── seat_booking.feature
│   ├── payment.feature
│   ├── cancellation.feature
│   └── seat_recommendation.feature
├── src/                              # core C++ implementation
│   ├── seat_recommender.h / .cpp     # AI seat recommendation algorithm
│   ├── booking_system.h / .cpp       # in-memory booking domain
│   └── main.cpp                      # CLI demo
└── step_definitions/                 # cucumber-cpp step definitions
    ├── world.h
    ├── auth_steps.cpp
    ├── booking_steps.cpp
    └── recommendation_steps.cpp
```

## 1. Build & run the AI demo (no Cucumber needed)

You only need a C++17 compiler and CMake 3.16+. Tested with MSVC 2022 and
MinGW-w64 GCC 13.

```powershell
cmake -S . -B build
cmake --build build --config Release
build\Release\trinity_demo.exe   # MSVC
# or
build\trinity_demo               # MinGW / Linux
```

Sample output (your numbers will differ because of the random occupancy seed):

```
Profile A: window seat, front, quiet ride
  #1  seat=1A    score=8.95  -> zone=FRONT, window=yes, ...
  #2  seat=1D    score=8.95  -> zone=FRONT, window=yes, ...
  ...
```

## 2. Use the Gherkin features in Cucumber Studio (Part 3.i & 3.ii)

1. Sign up at [https://studio.cucumberstudio.com/users/sign_up](https://studio.cucumberstudio.com/users/sign_up)
   (14-day free trial, no credit card required). The product is now
   hosted by SmartBear; the older `studio.cucumber.io` URL was retired.
2. Create a new project named **Trinity Travels Bus Booking**.
3. For each `.feature` file in `features/`, click **+ New Feature**, paste the
   Gherkin contents, and save. Take a screenshot of:
   - the **Features list** (left sidebar showing all 5 features),
   - each feature's **Scenario list** view, and
   - one open scenario showing the Given/When/Then steps.
4. Switch to the **Test Runs / Automated tests** tab to upload the
   step-definition results once you have built the project (see step 3 below).

## 3. Build the cucumber-cpp BDD test runner (Part 3.ii executable requirements)

This step installs Boost and `cucumber-cpp` and links the C++ step definitions.

### Windows (vcpkg)

```powershell
git clone https://github.com/microsoft/vcpkg.git
.\vcpkg\bootstrap-vcpkg.bat
.\vcpkg\vcpkg install boost-test boost-regex boost-thread boost-system `
                       boost-program-options boost-filesystem cucumber-cpp

cmake -S . -B build -DTRINITY_BUILD_BDD=ON `
      -DCMAKE_TOOLCHAIN_FILE=<path-to-vcpkg>/scripts/buildsystems/vcpkg.cmake
cmake --build build --config Release
```

### Linux / WSL

```bash
sudo apt-get install -y cmake g++ libboost-all-dev ruby-bundler
git clone https://github.com/cucumber/cucumber-cpp.git
cmake -S cucumber-cpp -B cucumber-cpp/build -DCUKE_ENABLE_EXAMPLES=OFF \
      -DCMAKE_INSTALL_PREFIX=$HOME/.local
cmake --build cucumber-cpp/build --target install

cmake -S . -B build -DTRINITY_BUILD_BDD=ON \
      -DCMAKE_PREFIX_PATH=$HOME/.local
cmake --build build
```

### Run the BDD suite

```bash
# Terminal 1 - run the C++ wire-server (publishes the step definitions)
./build/trinity_steps

# Terminal 2 - run the cucumber feature files against it
gem install cucumber bundler
cucumber features/
```

Take screenshots of the green/red results in your terminal **and** in the
Cucumber Studio Test-Runs view (after uploading the JSON report).

## 4. AI seat-recommendation algorithm (Part 3.iii)

The implementation lives in [`src/seat_recommender.cpp`](src/seat_recommender.cpp).
It uses a deterministic weighted-sum scoring function over four sub-scores
normalised to `[0,1]`:

| Sub-score | Description | Default weight |
|-----------|-------------|----------------|
| `windowMatch` | 1 if the seat satisfies the window/aisle preference | **3.0** |
| `zoneMatch` | 1 if the seat is in the requested FRONT/MIDDLE/BACK zone | **2.5** |
| `1 - occupancy/8` | Lower 8-neighbour occupancy is better | **2.0** |
| `doorProximity` | Closer to the door when quick exit is preferred | **1.5** |

Every recommendation is returned with a human-readable `explanation` so the
front-end can show the customer *why* the seat was suggested.

## 5. Reproducing the report's diagrams in Lucidchart

Each Mermaid diagram in `REPORT.md` is followed by a short
"How to redraw in Lucidchart" note that lists the shapes/connectors to use.
Take screenshots of the Lucidchart canvas at three zoom levels (100%, fit,
zoomed-into-detail) for every diagram.

## License & academic integrity

This code is provided for the SCS 2204 group assignment of the listed authors
(see cover page of `REPORT.md`). Do not redistribute outside the group.
