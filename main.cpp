#include <iostream>
#include <string>
#include <cstdlib>
#include <cstring>

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
    typedef SOCKET SocketType;
    #define CLOSE_SOCKET closesocket
#else
    #include <unistd.h>
    #include <arpa/inet.h>
    #include <sys/socket.h>
    typedef int SocketType;
    #define INVALID_SOCKET -1
    #define SOCKET_ERROR -1
    #define CLOSE_SOCKET close
#endif

std::string buildYamaSpecAppHTML() {
    return R"HTML(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>YamaSpec | Interactive Motorcycle Diagnostic & OEM Spec System</title>
<style>
    :root {
        --bg: #0b1120;
        --panel: #131c31;
        --card: #19253f;
        --border: #2a3b5c;
        --text: #f1f5f9;
        --muted: #94a3b8;
        --orange: #f97316;
        --blue: #3b82f6;
        --green: #22c55e;
        --purple: #a855f7;
    }
    * { box-sizing: border-box; }
    body {
        margin: 0;
        font-family: 'Segoe UI', system-ui, -apple-system, sans-serif;
        background: var(--bg);
        color: var(--text);
        line-height: 1.5;
    }
    header {
        background: linear-gradient(135deg, #0f172a, #1e3a8a);
        padding: 24px 20px;
        text-align: center;
        border-bottom: 3px solid var(--blue);
    }
    header h1 {
        margin: 0;
        font-size: 2rem;
        letter-spacing: 1.5px;
    }
    header p {
        margin: 6px 0 0;
        color: #cbd5e1;
        font-size: 0.95rem;
    }
    .wrapper {
        max-width: 1180px;
        margin: 24px auto 60px;
        padding: 0 20px;
    }
    /* Step 1: Vehicle Selector */
    .selector-bar {
        background: var(--panel);
        border: 1px solid var(--border);
        border-radius: 12px;
        padding: 20px;
        display: flex;
        flex-wrap: wrap;
        gap: 16px;
        align-items: center;
        justify-content: space-between;
        margin-bottom: 24px;
    }
    .selector-title {
        font-weight: 700;
        font-size: 1.05rem;
        color: #93c5fd;
    }
    .selector-controls {
        display: flex;
        flex-wrap: wrap;
        gap: 12px;
        align-items: center;
    }
    select, input[type="text"] {
        background: var(--card);
        color: var(--text);
        border: 1px solid var(--border);
        padding: 10px 14px;
        border-radius: 8px;
        font-size: 0.95rem;
        outline: none;
    }
    select:focus, input[type="text"]:focus {
        border-color: var(--blue);
    }
    .active-badge {
        background: rgba(59, 130, 246, 0.2);
        border: 1px solid var(--blue);
        color: #93c5fd;
        padding: 8px 14px;
        border-radius: 8px;
        font-weight: 600;
        font-size: 0.9rem;
    }

    /* Step 2: Main Menu (4 Functional Paths) */
    .menu-grid {
        display: grid;
        grid-template-columns: repeat(auto-fit, minmax(240px, 1fr));
        gap: 16px;
        margin-bottom: 28px;
    }
    .menu-btn {
        background: var(--panel);
        border: 2px solid var(--border);
        border-radius: 12px;
        padding: 18px;
        color: var(--text);
        text-align: left;
        cursor: pointer;
        transition: all 0.2s;
    }
    .menu-btn:hover { transform: translateY(-2px); }
    .menu-btn h3 { margin: 0 0 6px; font-size: 1.1rem; }
    .menu-btn p { margin: 0; font-size: 0.85rem; color: var(--muted); }

    .menu-btn[data-tab="diagnostic"].active { border-color: var(--orange); background: rgba(249, 115, 22, 0.12); }
    .menu-btn[data-tab="diagnostic"] h3 { color: var(--orange); }

    .menu-btn[data-tab="repair"].active { border-color: var(--blue); background: rgba(59, 130, 246, 0.12); }
    .menu-btn[data-tab="repair"] h3 { color: var(--blue); }

    .menu-btn[data-tab="compatibility"].active { border-color: var(--green); background: rgba(34, 197, 94, 0.12); }
    .menu-btn[data-tab="compatibility"] h3 { color: var(--green); }

    .menu-btn[data-tab="schematics"].active { border-color: var(--purple); background: rgba(168, 85, 247, 0.12); }
    .menu-btn[data-tab="schematics"] h3 { color: var(--purple); }

    /* Workspace Modules */
    .module-panel {
        display: none;
        background: var(--panel);
        border: 1px solid var(--border);
        border-radius: 12px;
        padding: 24px;
        margin-bottom: 28px;
    }
    .module-panel.active { display: block; }
    .step-flow {
        display: flex;
        flex-wrap: wrap;
        gap: 8px;
        margin-bottom: 20px;
        font-size: 0.8rem;
    }
    .flow-pill {
        background: var(--card);
        border: 1px solid var(--border);
        padding: 5px 10px;
        border-radius: 20px;
        color: var(--muted);
    }
    .box {
        background: var(--card);
        border: 1px solid var(--border);
        border-radius: 10px;
        padding: 18px;
        margin-top: 16px;
    }
    .btn {
        background: var(--blue);
        color: #fff;
        border: none;
        padding: 10px 18px;
        border-radius: 8px;
        font-weight: 600;
        cursor: pointer;
        font-size: 0.9rem;
    }
    .btn:hover { opacity: 0.9; }
    .btn-orange { background: var(--orange); }
    .btn-green { background: var(--green); color: #052e16; }

    table {
        width: 100%;
        border-collapse: collapse;
        margin-top: 12px;
        font-size: 0.9rem;
    }
    th, td {
        padding: 10px 12px;
        border-bottom: 1px solid var(--border);
        text-align: left;
    }
    th { color: var(--muted); font-weight: 600; }

    /* Schematics Interactive SVG */
    .schematic-layout {
        display: grid;
        grid-template-columns: 1.2fr 1fr;
        gap: 20px;
        align-items: start;
    }
    @media (max-width: 768px) {
        .schematic-layout { grid-template-columns: 1fr; }
    }
    svg.exploded-diagram {
        width: 100%;
        height: auto;
        background: #0f172a;
        border: 1px solid var(--border);
        border-radius: 10px;
    }
    .hotspot { cursor: pointer; transition: transform 0.15s; }
    .hotspot:hover circle { fill: #a855f7; }

    /* Final Output Banner */
    .final-output {
        background: linear-gradient(135deg, #064e3b, #0f172a);
        border: 2px solid var(--green);
        border-radius: 12px;
        padding: 20px 24px;
        display: flex;
        flex-wrap: wrap;
        justify-content: space-between;
        align-items: center;
        gap: 16px;
    }
    .final-output h3 { margin: 0 0 4px; color: #4ade80; }
    .final-output p { margin: 0; font-size: 0.9rem; color: #d1fae5; }
</style>
</head>
<body>

<header>
    <h1>YAMASPEC</h1>
    <p>Vehicle Diagnostic Engine, OEM Torque Guides, Fitment Finder &amp; Exploded Schematics</p>
</header>

<div class="wrapper">

    <!-- STEP 1: LANDING PAGE / VEHICLE SELECTOR -->
    <div class="selector-bar">
        <div>
            <div class="selector-title">1. Vehicle Selector (Filters All System Data)</div>
            <small style="color: var(--muted);">Define Specific Model &amp; Year to load OEM specifications</small>
        </div>
        <div class="selector-controls">
            <select id="modelSelect" onchange="updateVehicle()">
                <option value="NMAX">Yamaha NMAX 155</option>
                <option value="Aerox">Yamaha Aerox 155</option>
                <option value="Mio">Yamaha Mio i 125 / Soul i 125</option>
                <option value="Sniper 150">Yamaha Sniper 150 (MX King)</option>
            </select>
            <select id="yearSelect" onchange="updateVehicle()">
                <option value="2024">2024</option>
                <option value="2023">2023</option>
                <option value="2022">2022</option>
                <option value="2021">2021</option>
                <option value="2020">2020</option>
            </select>
            <div class="active-badge" id="activeVehicleBadge">Active: Yamaha NMAX 155 (2024)</div>
        </div>
    </div>

    <!-- STEP 2: MAIN MENU (SELECT FUNCTIONAL PATH) -->
    <div class="menu-grid">
        <button class="menu-btn active" data-tab="diagnostic" onclick="switchTab('diagnostic', this)">
            <h3>1. Diagnostic Module</h3>
            <p>Input symptoms/noise &rarr; Analyze root cause &rarr; Guided repair</p>
        </button>
        <button class="menu-btn" data-tab="repair" onclick="switchTab('repair', this)">
            <h3>2. Repair &amp; Torque Guides</h3>
            <p>Select procedure &rarr; Step-by-step steps &rarr; Exact OEM torque</p>
        </button>
        <button class="menu-btn" data-tab="compatibility" onclick="switchTab('compatibility', this)">
            <h3>3. Compatibility Finder</h3>
            <p>Select category &rarr; OEM vs Aftermarket fitment &amp; dimensions</p>
        </button>
        <button class="menu-btn" data-tab="schematics" onclick="switchTab('schematics', this)">
            <h3>4. Schematics DB</h3>
            <p>Interactive exploded diagram &rarr; Sub-component specs &amp; order</p>
        </button>
    </div>

    <!-- MODULE 1: DIAGNOSTIC MODULE -->
    <div id="tab-diagnostic" class="module-panel active">
        <div class="step-flow">
            <span class="flow-pill">Input Symptoms / Noise</span> &rarr;
            <span class="flow-pill">Analyze via Diagnostic Engine</span> &rarr;
            <span class="flow-pill">Identify Faulty Part / Root Cause</span> &rarr;
            <span class="flow-pill">Display Guided Repair Procedure</span>
        </div>

        <label for="symptomSelect" style="font-weight:600; display:block; margin-bottom:8px;">Select or Describe Symptom / Noise / Behavior:</label>
        <div style="display:flex; flex-wrap:wrap; gap:10px;">
            <select id="symptomSelect" style="flex:1; min-width:260px;"></select>
            <button class="btn btn-orange" onclick="runDiagnostic()">Analyze Symptom</button>
        </div>

        <div id="diagnosticResult" class="box" style="display:none;"></div>
    </div>

    <!-- MODULE 2: REPAIR & TORQUE GUIDES -->
    <div id="tab-repair" class="module-panel">
        <div class="step-flow">
            <span class="flow-pill">Select Specific Procedure</span> &rarr;
            <span class="flow-pill">Display Step-by-Step Repair Guide</span> &rarr;
            <span class="flow-pill">Show Exact OEM Torque Specifications</span>
        </div>

        <label for="procedureSelect" style="font-weight:600; display:block; margin-bottom:8px;">Select Specific Repair / Maintenance Procedure:</label>
        <select id="procedureSelect" onchange="renderRepairGuide()" style="width:100%; max-width:480px;"></select>

        <div id="repairResult" class="box"></div>
    </div>

    <!-- MODULE 3: COMPATIBILITY FINDER -->
    <div id="tab-compatibility" class="module-panel">
        <div class="step-flow">
            <span class="flow-pill">Select Component Category</span> &rarr;
            <span class="flow-pill">Cross-Reference OEM Specs</span> &rarr;
            <span class="flow-pill">Check Aftermarket Fitment</span> &rarr;
            <span class="flow-pill">Compatibility Result &amp; Requirements</span>
        </div>

        <label for="componentSelect" style="font-weight:600; display:block; margin-bottom:8px;">Select Component Category:</label>
        <select id="componentSelect" onchange="renderCompatibility()" style="width:100%; max-width:480px;">
            <option value="drivetrain">Drivetrain (CVT Belt / Rollers / Chain &amp; Sprockets)</option>
            <option value="brakes">Braking System (Brake Pads / Rotor Disc / Caliper)</option>
            <option value="suspension">Suspension &amp; Tires (Front Fork Oil / Rear Shock / Tire Size)</option>
            <option value="engine">Engine Service (Spark Plug / Engine Oil / Air Filter)</option>
        </select>

        <div id="compatibilityResult" class="box"></div>
    </div>

    <!-- MODULE 4: SCHEMATICS DB -->
    <div id="tab-schematics" class="module-panel">
        <div class="step-flow">
            <span class="flow-pill">Interactive Exploded View Diagram</span> &rarr;
            <span class="flow-pill">Click Specific Sub-Component</span> &rarr;
            <span class="flow-pill">Detailed Part Specs &amp; Assembly Order</span>
        </div>

        <div class="schematic-layout">
            <div>
                <p style="margin-top:0; color:var(--muted); font-size:0.9rem;">Click any numbered hotspot (1&ndash;5) on the exploded assembly below:</p>
                <svg class="exploded-diagram" viewBox="0 0 520 260" xmlns="http://www.w3.org/2000/svg">
                    <!-- Assembly Guide Axis -->
                    <line x1="40" y1="130" x2="480" y2="130" stroke="#334155" stroke-width="2" stroke-dasharray="6,6"/>
                    <!-- Part 1: Outer Cover -->
                    <rect x="45" y="75" width="55" height="110" rx="8" fill="#1e293b" stroke="#64748b" stroke-width="2"/>
                    <!-- Part 2: Primary Drive / Clutch Assembly -->
                    <circle cx="165" cy="130" r="42" fill="#1e293b" stroke="#94a3b8" stroke-width="2"/>
                    <circle cx="165" cy="130" r="16" fill="#0f172a" stroke="#94a3b8" stroke-width="2"/>
                    <!-- Part 3: Belt / Chain Link -->
                    <rect x="235" y="95" width="90" height="70" rx="25" fill="none" stroke="#38bdf8" stroke-width="4"/>
                    <!-- Part 4: Driven Pulley / Sprocket -->
                    <circle cx="380" cy="130" r="36" fill="#1e293b" stroke="#94a3b8" stroke-width="2"/>
                    <!-- Part 5: Retaining Nut & Washer -->
                    <polygon points="455,112 472,121 472,139 455,148 438,139 438,121" fill="#334155" stroke="#a855f7" stroke-width="2"/>

                    <!-- Hotspots -->
                    <g class="hotspot" onclick="selectSchematicPart(0)">
                        <circle cx="72" cy="50" r="15" fill="#3b82f6"/>
                        <text x="72" y="55" text-anchor="middle" fill="#fff" font-size="13" font-weight="bold">1</text>
                    </g>
                    <g class="hotspot" onclick="selectSchematicPart(1)">
                        <circle cx="165" cy="62" r="15" fill="#3b82f6"/>
                        <text x="165" y="67" text-anchor="middle" fill="#fff" font-size="13" font-weight="bold">2</text>
                    </g>
                    <g class="hotspot" onclick="selectSchematicPart(2)">
                        <circle cx="280" cy="65" r="15" fill="#3b82f6"/>
                        <text x="280" y="70" text-anchor="middle" fill="#fff" font-size="13" font-weight="bold">3</text>
                    </g>
                    <g class="hotspot" onclick="selectSchematicPart(3)">
                        <circle cx="380" cy="68" r="15" fill="#3b82f6"/>
                        <text x="380" y="73" text-anchor="middle" fill="#fff" font-size="13" font-weight="bold">4</text>
                    </g>
                    <g class="hotspot" onclick="selectSchematicPart(4)">
                        <circle cx="455" cy="82" r="15" fill="#3b82f6"/>
                        <text x="455" y="87" text-anchor="middle" fill="#fff" font-size="13" font-weight="bold">5</text>
                    </g>
                </svg>
            </div>

            <div id="schematicDetail" class="box" style="margin-top:0;"></div>
        </div>
    </div>

    <!-- FINAL OUTPUT -->
    <div class="final-output">
        <div>
            <h3>Final Output: Repair Successful, Safe Operation</h3>
            <p id="finalStatusText">Verify all fasteners are torqued to OEM specification before test riding.</p>
        </div>
        <button class="btn btn-green" onclick="confirmSafeOperation()">Confirm Torque &amp; Safe Operation</button>
    </div>

</div>

<script>
const yamahaDB = {
    "NMAX": {
        fullName: "Yamaha NMAX 155",
        type: "Scooter (VVA Liquid-Cooled)",
        diagnostics: [
            {
                symptom: "Dragging / shuddering vibration during low-speed takeoff",
                faultyPart: "CVT Clutch Shoe & Glazed Clutch Bell Housing",
                rootCause: "Carbon dust buildup and glazed friction pads inside the secondary pulley assembly.",
                procedureIndex: 0,
                steps: [
                    "Remove left crankcase CVT cover bolts in a criss-cross pattern.",
                    "Hold clutch bell with universal holder tool and remove the 19mm locknut.",
                    "Sand clutch shoe friction surfaces lightly with 180-grit sandpaper and clean bell with brake cleaner.",
                    "Reinstall and torque clutch housing nut to OEM spec (49 Nm)."
                ]
            },
            {
                symptom: "High-pitched whining or squealing from left rear case",
                faultyPart: "V-Belt Wear or Final Reduction Gear Bearing",
                rootCause: "V-belt width worn below 21.4 mm service limit or degraded 80W-90 gear oil.",
                procedureIndex: 1,
                steps: [
                    "Measure V-belt width using vernier calipers; replace if under 21.4 mm.",
                    "Drain final transmission gear oil via bottom drain bolt and inspect for metal shavings.",
                    "Refill with 150 mL Yamalube Scooter Gear Oil and torque drain bolt to 20 Nm."
                ]
            },
            {
                symptom: "Check Engine Light (Error Code 12 / 37) or rough idle",
                faultyPart: "Crankshaft Position Sensor (CPS) / IACV Valve",
                rootCause: "Loose stator connector plug or carbon fouling on Idle Air Control Valve.",
                procedureIndex: 2,
                steps: [
                    "Inspect wiring harness behind radiator for moisture or loose pins.",
                    "Clean throttle body bore and IACV pintle with throttle body cleaner.",
                    "Reset ECU fault memory via diagnostic tool and verify idle at 1,500-1,700 rpm."
                ]
            }
        ],
        procedures: [
            {
                title: "CVT Pulley & Clutch Bell Service",
                steps: [
                    "Remove 8mm crankcase cover bolts and detach CVT air duct.",
                    "Lock primary sheave and remove 17mm drive pulley nut.",
                    "Inspect roller weights (13g OEM) for flat spots; clean sliding ramps dry (no grease).",
                    "Reassemble primary and secondary sheaves and torque to exact OEM values."
                ],
                torques: [
                    { part: "Primary Drive Pulley Nut", spec: "49 Nm (4.9 m-kgf)" },
                    { part: "Secondary Clutch Housing Nut", spec: "49 Nm (4.9 m-kgf)" },
                    { part: "CVT Crankcase Cover Bolts", spec: "10 Nm (1.0 m-kgf)" }
                ]
            },
            {
                title: "Engine Oil & Final Gear Oil Change",
                steps: [
                    "Warm engine for 3 minutes, then place on center stand.",
                    "Remove 12mm engine oil drain plug and clean mesh strainer screen.",
                    "Install new O-ring, torque drain plug, and fill with 0.90 L SAE 10W-40 oil.",
                    "Drain and refill final transmission case with 0.15 L gear oil."
                ],
                torques: [
                    { part: "Engine Oil Drain Plug", spec: "20 Nm (2.0 m-kgf)" },
                    { part: "Final Gear Oil Drain Bolt", spec: "20 Nm (2.0 m-kgf)" },
                    { part: "Oil Strainer Cap", spec: "20 Nm (2.0 m-kgf)" }
                ]
            },
            {
                title: "Front & Rear Hydraulic Brake Pad Replacement",
                steps: [
                    "Remove caliper mounting bolts and slide caliper off rotor disc.",
                    "Push caliper piston back evenly while monitoring master cylinder fluid level.",
                    "Insert new OEM brake pads, apply high-temp grease to slide pins, and torque bolts."
                ],
                torques: [
                    { part: "Front Brake Caliper Mounting Bolts", spec: "35 Nm (3.5 m-kgf)" },
                    { part: "Rear Brake Caliper Mounting Bolts", spec: "27 Nm (2.7 m-kgf)" },
                    { part: "Brake Disc Rotor Bolts", spec: "18 Nm (1.8 m-kgf)" }
                ]
            }
        ],
        compatibility: {
            drivetrain: { oem: "V-Belt: 2DP-E7641-00 | Rollers: 20x12mm (13g x 6)", aftermarket: "Fits 20x12mm Dr. Pulley Sliders (11g-13g). Avoid oversized 20x15mm rollers.", req: "Keep pulley boss length at 48.2mm for proper belt alignment." },
            brakes: { oem: "Front/Rear Rotor: 230mm Hydraulic Disc (ABS Ring 44T)", aftermarket: "230mm floating rotors bolt-on; 260mm big disc requires radial caliper bracket.", req: "Must retain OEM ABS tone ring spacing (1.0mm sensor gap)." },
            suspension: { oem: "Front: 110/70-13 | Rear: 130/70-13 | Rear Shock: 335mm (V1) / 310mm (V2)", aftermarket: "Upsize rear tire up to 140/70-13 without fender rubbing.", req: "Verify model year eye-to-eye shock length (335mm vs 310mm)." },
            engine: { oem: "Spark Plug: NGK CPR8EA-9 | Oil: 900 mL 10W-40 JASO MB", aftermarket: "NGK CPR8EAIX-9 Iridium direct drop-in upgrade.", req: "Use JASO MB (dry clutch) oil only; do not use JASO MA wet-clutch oil." }
        },
        schematics: [
            { order: "Step 5 (Last)", name: "CVT Outer Crankcase Cover (2DP-E5411)", spec: "Die-cast aluminum cover w/ paper gasket; 8mm flange bolts (10 Nm)." },
            { order: "Step 2", name: "Primary Fixed & Sliding Sheave (2DP-E7620)", spec: "Houses 6x 13g roller weights (20x12mm) and cam slider pieces." },
            { order: "Step 3", name: "Double-Cogged V-Belt (2DP-E7641-00)", spec: "Standard width: 22.6 mm | Wear limit: 21.4 mm." },
            { order: "Step 1 (First)", name: "Secondary Torque Drive & Clutch Carrier", spec: "3-shoe centrifugal clutch; spring free length limit: 92.5 mm." },
            { order: "Step 4", name: "Primary & Secondary Locknuts (M12 / M14)", spec: "Torque to 49 Nm using universal pulley holder." }
        ]
    },
    "Aerox": {
        fullName: "Yamaha Aerox 155",
        type: "Sport Scooter (VVA Liquid-Cooled)",
        diagnostics: [
            {
                symptom: "Error Code 12 on speedometer & starter motor won't crank",
                faultyPart: "Stator / Crankshaft Position Sensor (CPS) Harness Socket",
                rootCause: "Overheated 3-pin generator connector under right side fairing.",
                procedureIndex: 0,
                steps: [
                    "Remove right side lower cowling and locate the white stator harness coupler.",
                    "Check for melted plastic terminals; replace coupler or solder direct weatherproof crimp.",
                    "Clear Error 12 from ECU and test Smart Motor Generator (SMG) silent start."
                ]
            },
            {
                symptom: "Knocking sound from CVT at idle that disappears when revved",
                faultyPart: "Worn Slider Pieces & Flat-Spotted Roller Weights",
                rootCause: "Excessive play between ramp plate and movable drive face.",
                procedureIndex: 1,
                steps: [
                    "Disassemble primary drive pulley and replace the 3 plastic slider pieces.",
                    "Install fresh 13g (20x12mm) roller weights with closed side facing thrust direction.",
                    "Torque drive pulley nut to 49 Nm."
                ]
            }
        ],
        procedures: [
            {
                title: "Stator / CPS Connector Inspection & Repair",
                steps: [
                    "Disconnect negative battery terminal before servicing charging harness.",
                    "Inspect 3-phase generator wires and CPS signal wires for heat discoloration.",
                    "Apply dielectric grease to cleaned terminals and secure away from exhaust header."
                ],
                torques: [
                    { part: "Rotor Magneto Nut", spec: "70 Nm (7.0 m-kgf)" },
                    { part: "Stator Coil Mounting Bolts", spec: "10 Nm (1.0 m-kgf)" }
                ]
            },
            {
                title: "Aerox CVT Overhaul & Torque Spec",
                steps: [
                    "Remove kick/CVT outer cover and clean air filter sponge.",
                    "Inspect V-belt (B65-E7641-00) for cracking along inner cogs.",
                    "Torque primary and secondary nuts to 49 Nm."
                ],
                torques: [
                    { part: "Primary Pulley Nut", spec: "49 Nm (4.9 m-kgf)" },
                    { part: "Clutch Bell Nut", spec: "49 Nm (4.9 m-kgf)" }
                ]
            }
        ],
        compatibility: {
            drivetrain: { oem: "V-Belt: B65-E7641-00 | Rollers: 20x12mm (13g)", aftermarket: "Compatible with NMAX 155 / Aerox 155 CVT pulley kits.", req: "Do not mix B65 belt with shorter Mio 125 belts." },
            brakes: { oem: "Front: 230mm Disc | Rear: 130mm Mechanical Drum", aftermarket: "260mm front rotor w/ bracket; rear disc conversion requires swingarm bracket.", req: "Adjust rear brake free play to 10-20 mm at lever." },
            suspension: { oem: "Front: 110/80-14 | Rear: 140/70-14 | Dual Shocks: 305mm", aftermarket: "Fits up to 150/70-14 rear tire; 305mm sub-tank shocks.", req: "Maintain 305mm shock length to prevent center-stand ground clearance loss." },
            engine: { oem: "Spark Plug: NGK CPR8EA-9 | Coolant: 0.48 L | Oil: 0.90 L", aftermarket: "NGK Iridium CPR8EAIX-9 & high-flow washable air filter.", req: "Bleed radiator air screw after coolant replacement." }
        },
        schematics: [
            { order: "Step 5 (Last)", name: "Left Crankcase Cover (B65-E5411)", spec: "Torque 8mm bolts to 10 Nm." },
            { order: "Step 2", name: "Movable Drive Face & Ramp Plate", spec: "Uses 3x damper sliders and 6x 13g rollers." },
            { order: "Step 3", name: "V-Belt (B65-E7641-00)", spec: "Width: 22.6 mm | Service limit: 21.4 mm." },
            { order: "Step 1 (First)", name: "Secondary Sheave & Torque Cam", spec: "Greased with Yamaha Grease H inside guide pins." },
            { order: "Step 4", name: "Pulley Flange Nuts (M12)", spec: "Tighten to 49 Nm." }
        ]
    },
    "Mio": {
        fullName: "Yamaha Mio i 125 / Soul i 125",
        type: "Blue Core Air-Cooled Scooter",
        diagnostics: [
            {
                symptom: "Hard starting in the morning & backfiring on deceleration",
                faultyPart: "Tight Intake/Exhaust Valve Clearance or Dirty Fuel Injector",
                rootCause: "Valve lash tightened below OEM spec over mileage, reducing compression.",
                procedureIndex: 0,
                steps: [
                    "Set piston to Top Dead Center (TDC) on compression stroke.",
                    "Adjust Intake valve to 0.08-0.12 mm and Exhaust valve to 0.12-0.16 mm.",
                    "Torque tappet locknuts to 7 Nm and inspect spark plug gap (0.7-0.8 mm)."
                ]
            },
            {
                symptom: "Sluggish acceleration & high fuel consumption",
                faultyPart: "Clogged Viscous Paper Air Filter & Worn CVT Rollers",
                rootCause: "Restricted airflow causing rich fuel trim in Blue Core ECU.",
                procedureIndex: 1,
                steps: [
                    "Replace viscous paper air filter element (do not blow with compressed air).",
                    "Replace worn 10g (20x12mm) roller weights and clean CVT dust.",
                    "Torque CVT nuts to 49 Nm."
                ]
            }
        ],
        procedures: [
            {
                title: "Valve Clearance Adjustment (Blue Core 125)",
                steps: [
                    "Remove cylinder head breather cover and align 'I' mark on flywheel with crankcase pointer.",
                    "Slide feeler gauge between rocker arm screw and valve stem.",
                    "Hold adjuster screw and torque locknut to 7 Nm."
                ],
                torques: [
                    { part: "Valve Adjuster Locknut", spec: "7 Nm (0.7 m-kgf)" },
                    { part: "Cylinder Head Cover Bolts", spec: "10 Nm (1.0 m-kgf)" },
                    { part: "Spark Plug (CR6HSA)", spec: "13 Nm (1.3 m-kgf)" }
                ]
            },
            {
                title: "Mio 125 Engine Oil & CVT Service",
                steps: [
                    "Drain 0.80 L engine oil via 12mm drain bolt.",
                    "Inspect V-belt (2PH-E7641-00) and 10g roller weights.",
                    "Torque drain plug to 20 Nm and CVT nuts to 49 Nm."
                ],
                torques: [
                    { part: "Engine Oil Drain Bolt", spec: "20 Nm (2.0 m-kgf)" },
                    { part: "Primary & Secondary CVT Nuts", spec: "49 Nm (4.9 m-kgf)" }
                ]
            }
        ],
        compatibility: {
            drivetrain: { oem: "V-Belt: 2PH-E7641-00 | Rollers: 20x12mm (10g)", aftermarket: "9g-10g rollers for city acceleration; 11g for top-end cruising.", req: "Use 2PH belt only; NMAX/Aerox belts are too long." },
            brakes: { oem: "Front: 190mm Hydraulic Disc | Rear: 130mm Drum", aftermarket: "220mm front disc conversion with caliper bracket.", req: "DOT 3 or DOT 4 brake fluid only." },
            suspension: { oem: "Front: 70/90-14 | Rear: 80/90-14 | Single Rear Shock: 300mm", aftermarket: "Up to 80/90-14 front and 100/80-14 rear tire.", req: "300mm single-side rear shock mount." },
            engine: { oem: "Spark Plug: NGK CR6HSA | Engine Oil: 800 mL 10W-40", aftermarket: "NGK CR6HIX Iridium spark plug.", req: "Air-cooled engine; keep cooling fan shroud clean of mud/debris." }
        },
        schematics: [
            { order: "Step 5 (Last)", name: "CVT Crankcase Cover (2PH-E5411)", spec: "Torque 8mm cover bolts to 10 Nm." },
            { order: "Step 2", name: "Primary Drive Sheave & 10g Rollers", spec: "6x 10g rollers (20x12mm)." },
            { order: "Step 3", name: "V-Belt (2PH-E7641-00)", spec: "Width: 19.7 mm | Service limit: 18.5 mm." },
            { order: "Step 1 (First)", name: "Secondary Clutch & Torque Cam", spec: "Inspect clutch shoe lining thickness (min 1.0 mm)." },
            { order: "Step 4", name: "Drive & Driven Pulley Nuts", spec: "Torque to 49 Nm." }
        ]
    },
    "Sniper 150": {
        fullName: "Yamaha Sniper 150 (MX King)",
        type: "150cc Liquid-Cooled 5-Speed Underbone",
        diagnostics: [
            {
                symptom: "Clutch slipping at high RPM or hard neutral shifting",
                faultyPart: "Worn Friction Clutch Plates & Weak Clutch Springs",
                rootCause: "Friction disc thickness worn below 2.7 mm or incorrect cable free play.",
                procedureIndex: 0,
                steps: [
                    "Check clutch lever free play first (adjust to 10-15 mm at lever end).",
                    "If slipping persists, drain oil, remove right crankcase cover, and remove 4 clutch springs.",
                    "Soak new OEM friction plates in fresh 10W-40 JASO MA2 oil for 15 minutes before assembly.",
                    "Torque clutch spring bolts evenly to 8 Nm and hub nut to 70 Nm."
                ]
            },
            {
                symptom: "Rattling chain noise & uneven rear wheel power delivery",
                faultyPart: "Stretched 428 Drive Chain & Hooked Sprocket Teeth",
                rootCause: "Chain slack exceeded 35 mm limit or worn cush-drive hub rubbers.",
                procedureIndex: 1,
                steps: [
                    "Measure chain slack midway between sprockets; adjust to 25-35 mm.",
                    "Check rear wheel cush-drive damper rubbers for play.",
                    "Torque rear axle nut to 59 Nm after aligning swingarm chain marks."
                ]
            }
        ],
        procedures: [
            {
                title: "Wet Multi-Plate Clutch Replacement",
                steps: [
                    "Drain engine oil (0.95 L) and remove right footrest & clutch cover.",
                    "Remove 4 clutch spring bolts in a star pattern.",
                    "Alternate friction plates and steel clutch plates; align pressure plate punch marks.",
                    "Torque clutch boss nut to 70 Nm and cover bolts to 10 Nm."
                ],
                torques: [
                    { part: "Clutch Boss Center Nut", spec: "70 Nm (7.0 m-kgf)" },
                    { part: "Clutch Spring Bolts", spec: "8 Nm (0.8 m-kgf)" },
                    { part: "Right Crankcase Cover Bolts", spec: "10 Nm (1.0 m-kgf)" }
                ]
            },
            {
                title: "Drive Chain Adjustment & Engine Oil Service",
                steps: [
                    "Loosen rear axle nut (19mm) and adjust both chain pullers equally.",
                    "Verify 25-35 mm chain slack and torque rear axle to 59 Nm.",
                    "Replace paper oil filter element and fill with 0.95 L 10W-40 JASO MA2 oil."
                ],
                torques: [
                    { part: "Rear Axle Nut", spec: "59 Nm (5.9 m-kgf)" },
                    { part: "Rear Sprocket Nuts", spec: "43 Nm (4.3 m-kgf)" },
                    { part: "Engine Oil Drain Bolt", spec: "20 Nm (2.0 m-kgf)" }
                ]
            }
        ],
        compatibility: {
            drivetrain: { oem: "Chain: 428H-122L | Sprockets: 14T Front / 42T Rear", aftermarket: "428 O-Ring/X-Ring chain; 14T/43T for acceleration or 15T/42T for highway.", req: "Maintain 25-35 mm chain slack with rider weight." },
            brakes: { oem: "Front: 245mm Single-Pot Disc | Rear: 203mm Disc", aftermarket: "267mm-300mm floating front disc with caliper relocation bracket.", req: "Use DOT 4 brake fluid." },
            suspension: { oem: "Front: 70/90-17 | Rear: 120/70-17 | Monoshock: 205mm", aftermarket: "80/90-17 front & 130/70-17 rear tire; 205mm adjustable monoshock.", req: "Keep 205mm eye-to-eye monoshock length to preserve swingarm geometry." },
            engine: { oem: "Spark Plug: NGK CPR8EA-9 | Oil: 950 mL (1000 mL w/ filter) JASO MA2", aftermarket: "NGK CPR8EAIX-9 Iridium & 150cc/155cc bore kits.", req: "Must use JASO MA / MA2 wet-clutch motorcycle oil." }
        },
        schematics: [
            { order: "Step 5 (Last)", name: "Right Crankcase Clutch Cover (2ND-E5421)", spec: "Uses dowel pins + gasket; torque bolts to 10 Nm." },
            { order: "Step 2", name: "Clutch Boss & Friction/Steel Plate Stack", spec: "4x friction plates (min thickness 2.7 mm) + 3x steel plates." },
            { order: "Step 3", name: "Primary Driven Gear & Push Rod", spec: "Includes steel ball bearing between push rod 1 & 2." },
            { order: "Step 1 (First)", name: "Pressure Plate & 4x Coil Springs", spec: "Spring free length limit: 38.0 mm; torque bolts to 8 Nm." },
            { order: "Step 4", name: "Clutch Center Locknut (M16)", spec: "Bend lock washer tab and torque to 70 Nm." }
        ]
    }
};

let currentModel = "NMAX";
let currentYear = "2024";
let currentSchematicIdx = 0;

function updateVehicle() {
    currentModel = document.getElementById("modelSelect").value;
    currentYear = document.getElementById("yearSelect").value;
    const data = yamahaDB[currentModel];

    document.getElementById("activeVehicleBadge").textContent =
        "Active: " + data.fullName + " (" + currentYear + ")";

    // Populate Diagnostic Symptoms
    const symSel = document.getElementById("symptomSelect");
    symSel.innerHTML = "";
    data.diagnostics.forEach((d, idx) => {
        const opt = document.createElement("option");
        opt.value = idx;
        opt.textContent = d.symptom;
        symSel.appendChild(opt);
    });
    document.getElementById("diagnosticResult").style.display = "none";

    // Populate Repair Procedures
    const procSel = document.getElementById("procedureSelect");
    procSel.innerHTML = "";
    data.procedures.forEach((p, idx) => {
        const opt = document.createElement("option");
        opt.value = idx;
        opt.textContent = p.title;
        procSel.appendChild(opt);
    });

    renderRepairGuide();
    renderCompatibility();
    selectSchematicPart(0);
}

function switchTab(tabName, btnEl) {
    document.querySelectorAll(".menu-btn").forEach(b => b.classList.remove("active"));
    btnEl.classList.add("active");

    document.querySelectorAll(".module-panel").forEach(p => p.classList.remove("active"));
    document.getElementById("tab-" + tabName).classList.add("active");
}

function runDiagnostic() {
    const idx = document.getElementById("symptomSelect").value;
    const diag = yamahaDB[currentModel].diagnostics[idx];
    const box = document.getElementById("diagnosticResult");

    let stepsHTML = "<ol style='margin:8px 0 14px; padding-left:20px;'>";
    diag.steps.forEach(s => stepsHTML += "<li>" + s + "</li>");
    stepsHTML += "</ol>";

    box.innerHTML = `
        <div style="color:#fb923c; font-weight:700; margin-bottom:6px;">Diagnostic Engine Analysis (${yamahaDB[currentModel].fullName} ${currentYear}):</div>
        <p style="margin:4px 0;"><strong>Identified Faulty Part:</strong> ${diag.faultyPart}</p>
        <p style="margin:4px 0 12px; color:var(--muted);"><strong>Root Cause:</strong> ${diag.rootCause}</p>
        <strong>Guided Repair Procedure:</strong>
        ${stepsHTML}
        <button class="btn" onclick="jumpToRepair(${diag.procedureIndex})">Open Full OEM Torque Guide &rarr;</button>
    `;
    box.style.display = "block";
}

function jumpToRepair(procIdx) {
    const repairBtn = document.querySelector('.menu-btn[data-tab="repair"]');
    switchTab("repair", repairBtn);
    document.getElementById("procedureSelect").value = procIdx;
    renderRepairGuide();
}

function renderRepairGuide() {
    const idx = document.getElementById("procedureSelect").value || 0;
    const proc = yamahaDB[currentModel].procedures[idx];
    const box = document.getElementById("repairResult");

    let stepsHTML = "<ol style='padding-left:20px; margin-top:8px;'>";
    proc.steps.forEach(s => stepsHTML += "<li style='margin-bottom:6px;'>" + s + "</li>");
    stepsHTML += "</ol>";

    let torqueRows = "";
    proc.torques.forEach(t => {
        torqueRows += `<tr><td>${t.part}</td><td style="color:#60a5fa; font-weight:700;">${t.spec}</td></tr>`;
    });

    box.innerHTML = `
        <h4 style="margin:0 0 8px; color:#93c5fd;">Step-by-Step Guide: ${proc.title} (${currentYear})</h4>
        ${stepsHTML}
        <h4 style="margin:16px 0 4px; color:#93c5fd;">Exact OEM Torque Specifications</h4>
        <table>
            <thead><tr><th>Fastener / Component</th><th>OEM Torque Spec</th></tr></thead>
            <tbody>${torqueRows}</tbody>
        </table>
    `;
}

function renderCompatibility() {
    const cat = document.getElementById("componentSelect").value;
    const comp = yamahaDB[currentModel].compatibility[cat];
    const box = document.getElementById("compatibilityResult");

    box.innerHTML = `
        <h4 style="margin:0 0 10px; color:#4ade80;">Fitment Cross-Reference: ${yamahaDB[currentModel].fullName} (${currentYear})</h4>
        <table>
            <tbody>
                <tr><th style="width:220px;">OEM Reference Spec</th><td>${comp.oem}</td></tr>
                <tr><th>Aftermarket Fitment</th><td>${comp.aftermarket}</td></tr>
                <tr><th>Compatibility Requirement</th><td style="color:#fde047;">${comp.req}</td></tr>
            </tbody>
        </table>
    `;
}

function selectSchematicPart(partIdx) {
    currentSchematicIdx = partIdx;
    const part = yamahaDB[currentModel].schematics[partIdx];
    const detail = document.getElementById("schematicDetail");

    detail.innerHTML = `
        <span style="background:rgba(168,85,247,0.2); color:#d8b4fe; padding:3px 8px; border-radius:4px; font-size:0.75rem; font-weight:700;">
            Callout #${partIdx + 1} &bull; Assembly Order: ${part.order}
        </span>
        <h4 style="margin:10px 0 6px; color:#fff;">${part.name}</h4>
        <p style="margin:0; color:var(--muted); font-size:0.9rem;">${part.spec}</p>
    `;
}

function confirmSafeOperation() {
    document.getElementById("finalStatusText").innerHTML =
        "<strong>VERIFIED:</strong> " + yamahaDB[currentModel].fullName + " (" + currentYear +
        ") passed OEM torque &amp; safety checks. Ready for safe operation.";
}

// Initialize on load
updateVehicle();
</script>
</body>
</html>)HTML";
}

int main() {
#ifdef _WIN32
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "WSAStartup failed.\n";
        return 1;
    }
#endif

    int port = 8080;
    if (const char* env_port = std::getenv("PORT")) {
        port = std::atoi(env_port);
    }

    SocketType server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == INVALID_SOCKET) {
        std::cerr << "Failed to create socket.\n";
        return 1;
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, (const char*)&opt, sizeof(opt));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) == SOCKET_ERROR) {
        std::cerr << "Bind failed on port " << port << "\n";
        CLOSE_SOCKET(server_fd);
        return 1;
    }

    if (listen(server_fd, 10) == SOCKET_ERROR) {
        std::cerr << "Listen failed.\n";
        CLOSE_SOCKET(server_fd);
        return 1;
    }

    std::cout << "YamaSpec C++ server running at http://localhost:" << port << std::endl;

    std::string html = buildYamaSpecAppHTML();
    std::string response =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html; charset=UTF-8\r\n"
        "Content-Length: " + std::to_string(html.size()) + "\r\n"
        "Connection: close\r\n\r\n" + html;

    while (true) {
        sockaddr_in client_addr{};
        socklen_t client_len = sizeof(client_addr);
        SocketType client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_len);

        if (client_fd != INVALID_SOCKET) {
            char buffer[1024] = {0};
            recv(client_fd, buffer, sizeof(buffer) - 1, 0);
            send(client_fd, response.c_str(), static_cast<int>(response.size()), 0);
            CLOSE_SOCKET(client_fd);
        }
    }

    CLOSE_SOCKET(server_fd);
#ifdef _WIN32
    WSACleanup();
#endif
    return 0;
}
