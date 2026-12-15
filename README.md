<div align="center">

<img src="Images/lumilink-banner.svg" alt="LumiLink: Connecting Machines Through Light. Exploring the Future Beneath the Surface." width="100%">

<h1>LumiLink</h1>

**Laser-based optical communication and underwater robotics**

![Stage](https://img.shields.io/badge/Stage-Early_prototype-00B4D8?style=flat-square&labelColor=0A1628)
![Optical link in air](https://img.shields.io/badge/Optical_link_(air)-Demonstrated-1F9D6B?style=flat-square&labelColor=0A1628)
![Underwater ROV](https://img.shields.io/badge/Underwater_ROV-Planned-3A6EA5?style=flat-square&labelColor=0A1628)
![Underwater optical link](https://img.shields.io/badge/Underwater_optical_link-Research-6B5FB5?style=flat-square&labelColor=0A1628)

[Status](#development-status) ·
[Prototype](#current-prototype-laser-communication-in-air) ·
[Underwater link](#research-direction-underwater-optical-communication) ·
[ROV](#planned-platform-underwater-rov) ·
[Roadmap](#roadmap) ·
[Validation](#experimental-validation) ·
[Contact](#contact)

</div>

## Overview

LumiLink is an early-stage deep-tech startup, founded by Ashad Ikram, working on two connected problems: sending data between machines with laser light, and building robots that can operate underwater.

Radio works well for most machines on land. It works poorly underwater, where signals fade quickly, and a cable limits how far and how freely a robot can move. Light is a promising alternative over short distances, and it is the thread that connects our work.

**Today**, we have a working two-board prototype that sends text messages through the air over a laser beam. **Next**, we plan to make that link measurable and reliable, build a compact and affordable remotely operated vehicle (ROV), and investigate carrying the optical link underwater.

> **Our vision:** to develop intelligent communication and robotic systems that enable reliable data exchange and autonomous operations in environments where conventional technologies face limitations.

## Development status

This table is the reference for what exists and what does not. Later sections use the same labels, with ⚪ marking long-term vision.

| 🟢 Current work | 🔵 In development or planned | 🟣 Future research |
| :--- | :--- | :--- |
| ESP32-based laser communication prototype | More reliable packet communication | AI-assisted autonomous ROVs |
| Optical transmitter and receiver | Adaptive signal processing | Multi-robot optical communication |
| Binary data transmission | Underwater ROV development | Advanced underwater networks |
| Manchester encoding | Underwater optical communication experiments | Terrestrial and space optical communication |
| Preamble synchronization | Robotics automation | |
| Checksum-based verification | | |

## Current prototype: laser communication in air

🟢 **Current work.** Two ESP32 boards exchange a message using nothing but a modulated laser beam. One encodes text typed into a serial terminal and switches the laser on and off. The other detects the light, rebuilds the message, checks it for errors and prints it.

### Architecture

```mermaid
flowchart TB
    subgraph TX["TRANSMITTER: ESP32"]
        direction LR
        A["User message<br/>(Serial input)"] --> B["Binary<br/>conversion"]
        B --> C["Packet formation<br/>0xD5 preamble + checksum"]
        C --> D["Manchester<br/>encoding"]
        D --> E["Laser module<br/>GPIO25"]
    end

    subgraph RX["RECEIVER: ESP32"]
        direction LR
        F["LM393 light sensor<br/>GPIO34, active-low"] --> G["Signal and Manchester<br/>decoding"]
        G --> H["Checksum<br/>verification"]
        H --> I["Original message<br/>(Serial Monitor)"]
    end

    TX == "Laser beam through air" ==> RX

    classDef logic fill:#12304F,stroke:#4C8DC7,color:#F2F8FC
    classDef optic fill:#006F8A,stroke:#48CAE4,color:#FFFFFF
    class A,B,C,D,G,H,I logic
    class E,F optic
    style TX fill:none,stroke:#2B85A8,color:#2B85A8
    style RX fill:none,stroke:#2B85A8,color:#2B85A8
```

### How each stage works

| Stage | What happens | Why it is there |
| :--- | :--- | :--- |
| Binary conversion | Each character becomes a sequence of bits. | The laser has two states, on and off. |
| Packet formation | The bits are framed with a `0xD5` preamble and a checksum. | The receiver needs to know where a message starts and whether it arrived intact. |
| Manchester encoding | Every bit is sent as a transition between light and dark. | A guaranteed transition in each bit lets the receiver recover timing without a shared clock. |
| Optical transmission | GPIO25 switches the laser in step with the encoded signal. | This is on-off keying, the simplest form of optical modulation. |
| Optical detection | The LM393 module compares the light level with a set threshold. | It turns changing light into a clean digital signal for GPIO34. |
| Decoding | The firmware recovers the bits from the transitions. | This reverses the Manchester encoding. |
| Checksum verification | The receiver recalculates the checksum and compares the two. | A mismatch reveals corrupted data. |

### Pin configuration

| Board | Signal | Pin | Notes |
| :--- | :--- | :---: | :--- |
| Transmitter | Laser control | GPIO25 | Digital output |
| Receiver | LM393 digital output | GPIO34 | Active-low: light detected reads `LOW` |

GPIO34 is input-only on the ESP32 and has no internal pull-up resistor, so the sensor module must drive the line or provide its own pull-up.[^1]

### Known limits

- **Errors are detected, not corrected.** A failed checksum identifies a bad message. Automatic recovery is planned for Phase 2.
- **The link is not encrypted.** A narrow beam is harder to intercept than a radio broadcast, but that is not a substitute for encryption, which is also planned for Phase 2.
- **The sensor is a threshold detector.** It reports light or dark, not signal strength, and its response time may limit speed. A faster optical receiver is under consideration.
- **Performance is not yet characterized.** Range, speed and error rate will appear under [Experimental validation](#experimental-validation) once measured.

> [!WARNING]
> **Laser safety.** Never look into the beam or point it at people, animals, vehicles or aircraft. Check the class marked on your laser module, keep the beam below eye level, and remove reflective objects from its path.

### Prototype images

| Image | Planned file |
| :--- | :--- |
| Full two-board setup | `Images/prototype-overview.jpg` |
| Transmitter with laser module | `Images/transmitter.jpg` |
| Receiver with LM393 sensor | `Images/receiver.jpg` |
| Received message in Serial Monitor | `Images/serial-monitor-output.png` |

<!-- When the real photographs are uploaded, replace the table above with:
<p align="center">
  <img src="Images/prototype-overview.jpg" alt="Two-ESP32 laser communication prototype" width="100%">
  <img src="Images/transmitter.jpg" alt="Transmitter: ESP32 and laser module" width="49%">
  <img src="Images/receiver.jpg" alt="Receiver: ESP32 and LM393 light sensor" width="49%">
  <img src="Images/serial-monitor-output.png" alt="Message received in the Serial Monitor" width="100%">
</p>
-->

## Research direction: underwater optical communication

🟣 **Future research.** The prototype above works in air. LumiLink has not yet demonstrated an underwater link, and water is a different optical problem that will need different hardware.

### Why light?

| Method | Strength underwater | Limitation underwater |
| :--- | :--- | :--- |
| Radio | Familiar, mature technology | Severely attenuated, especially in seawater |
| Acoustic | Useful over long distances | Limited bandwidth and high latency |
| Optical | High data rates and low latency over short distances | Needs alignment and suitable water conditions |

Published surveys describe these trade-offs in detail.[^2][^3] We see optical links as a complement to acoustic systems, suited to robots working close to each other or to a station.

### Engineering questions

| Challenge | What we need to investigate |
| :--- | :--- |
| **Absorption** | Which wavelength suits the target water. Seawater absorbs blue-green light least,[^4] so a red laser suited to air is a poor starting point. |
| **Scattering and turbidity** | How suspended particles spread and weaken the beam, and how quickly performance falls as water becomes cloudier. |
| **Beam alignment** | How to hold a link between two moving vehicles, including the trade-off between a narrow beam and a wider, weaker one. |
| **Receiver sensitivity** | Which photodetectors and amplifiers can recover a weak signal at useful speeds. |
| **Ambient light** | How to reject sunlight near the surface, using optical filters and signal processing. |
| **Waterproof enclosures** | How to seal the electronics behind a window that stays clear, strong and optically aligned. |
| **Testing** | How to progress from a tank with controlled turbidity to open water. |

### Potential uses

- Data transfer between underwater robots.
- Short-range links between an ROV and a surface or docking station.
- Collecting data from underwater sensor networks.
- Real-time exchange of sensor information between cooperating vehicles.

## Planned platform: underwater ROV

🔵 **Planned.** Our first objective is a compact, affordable ROV that moves predictably, carries a camera and can be operated safely from the surface. The design below is a proposal, not a description of finished hardware.

```mermaid
flowchart TB
    S["Surface control station<br/>pilot controls, video, telemetry"]
    V["Camera and<br/>video system"]
    D["Depth and<br/>orientation sensors"]

    subgraph HULL["WATERPROOF ELECTRONICS ENCLOSURE"]
        C["Embedded controller<br/>ESP32 or suitable alternative"]
        M["Motor drivers / ESCs"]
        P["Power management<br/>supplies all subsystems"]
        C -- "control" --> M
        C -- "power" --- P
    end

    V --> C
    S <== "communication interface" ==> C
    D --> C
    M -- "drive" --> T["Thrusters"]

    classDef plan fill:#16355C,stroke:#5B9BD5,color:#F2F8FC
    classDef surf fill:#006F8A,stroke:#48CAE4,color:#FFFFFF
    class C,P,M,V,D,T plan
    class S surf
    style HULL fill:none,stroke:#2B85A8,color:#2B85A8
```

<div align="center"><sub>Planned architecture. Component choices may change during design.</sub></div>

| Subsystem | Design considerations |
| :--- | :--- |
| Enclosure and connectors | Pressure rating, sealing, cable strain relief and leak testing |
| Propulsion | Thruster count and layout, with motor drivers or ESCs chosen to match |
| Power | Supply sizing, regulation, and isolating motor noise from sensitive electronics |
| Camera and video | May need a dedicated processor, since live video is demanding for a microcontroller |
| Sensing | Depth and orientation first, to support stable manual control |
| Surface station | Pilot input, live video and vehicle health in one place |

**Later possibilities** include multi-thruster control, live sensor monitoring, navigation assistance, automated movement, obstacle detection, underwater mapping and an integrated optical link. None of these has been implemented.

## Long-term concept: an integrated ecosystem

🟣 **Conceptual.** This is where the two lines of work meet. An ROV connected to the surface uses a short-range optical link to exchange data with a second robot or receiver.

```mermaid
flowchart TB
    A["Surface Control Station"]
    B["Underwater ROV"]
    C["Optical Communication Module"]
    D(["Underwater Optical Link"])
    E["Second Underwater Robot / Receiver"]

    A <-- "commands, video, telemetry" --> B
    B <-- "data" --> C
    C <-. "modulated light" .-> D
    D <-. "modulated light" .-> E

    classDef concept fill:#2C2A5A,stroke:#8E86DB,color:#F5F4FF,stroke-dasharray:5 4
    classDef light fill:#006F8A,stroke:#48CAE4,color:#FFFFFF,stroke-dasharray:5 4
    class A,B,C,E concept
    class D light
```

<div align="center"><sub>Conceptual architecture. This system has not been built.</sub></div>

## Roadmap

Phases show technical order, not delivery dates.

```mermaid
flowchart LR
    P1["PHASE 1<br/>Foundation"] --> P2["PHASE 2<br/>Intelligent<br/>optical link"]
    P2 --> P3["PHASE 3<br/>Underwater<br/>robotics"]
    P3 --> P4["PHASE 4<br/>Underwater<br/>optical link"]
    P4 --> P5["PHASE 5<br/>Autonomous<br/>robotics"]
    P5 --> P6["PHASE 6<br/>Long-term<br/>vision"]

    classDef now fill:#146C4A,stroke:#4FD1A1,color:#FFFFFF
    classDef plan fill:#16355C,stroke:#5B9BD5,color:#F2F8FC
    classDef research fill:#2C2A5A,stroke:#8E86DB,color:#F5F4FF
    classDef vision fill:#26303B,stroke:#93A1B0,color:#F4F7FA,stroke-dasharray:5 4
    class P1 now
    class P2,P3 plan
    class P4,P5 research
    class P6 vision
```

| Phase | Status | Scope |
| :--- | :--- | :--- |
| **1. Foundation** | 🟢 Current work | <ul><li>Reliable laser transmitter and receiver</li><li>Improved binary and packet-based communication</li><li>Better synchronization and error detection</li><li>Distance and environmental testing</li></ul> |
| **2. Intelligent optical communication** | 🔵 Planned | <ul><li>Adaptive transmission speed</li><li>Signal-quality monitoring</li><li>Automatic error recovery</li><li>Encryption and device authentication</li><li>Improved optical alignment</li><li>Multiple-device communication</li></ul> |
| **3. Underwater robotics** | 🔵 Planned | <ul><li>Underwater ROV prototype</li><li>Camera and sensor integration</li><li>Thruster control</li><li>Surface control station</li><li>Movement and control tests in water</li></ul> |
| **4. Underwater optical communication** | 🟣 Research | <ul><li>Selection of underwater transmitters and receivers</li><li>Underwater data transmission experiments</li><li>Reliability under different water conditions</li><li>Integration with ROV platforms</li><li>Robot-to-robot communication</li></ul> |
| **5. Autonomous robotics** | 🟣 Research | <ul><li>AI-assisted navigation and autonomous movement</li><li>Obstacle detection</li><li>Sensor fusion</li><li>Intelligent mission execution</li><li>Underwater mapping and exploration</li></ul> |
| **6. Long-term technology vision** | ⚪ Vision | <ul><li>Underwater robotic networks</li><li>Autonomous underwater inspection</li><li>Industrial underwater monitoring</li><li>Intelligent optical communication networks</li><li>Terrestrial free-space optical links</li><li>Research into space and satellite optical communication</li></ul> |

## Experimental validation

We intend to publish results with the conditions under which they were measured, including failures. **No performance figures have been published yet**, and `TBD` marks every value still to be measured.

### Optical link in air

| Metric | How it will be measured | Conditions to record | Result |
| :--- | :--- | :--- | :---: |
| Transmission distance | Longest distance that meets a set packet delivery target | Bit rate, lighting | TBD |
| Data transmission speed | Payload bits delivered per second, excluding framing | Distance | TBD |
| Packet delivery ratio | Valid packets received ÷ packets sent | Distance, bit rate | TBD |
| Bit error rate | Incorrect bits ÷ total bits, using a known test pattern | Distance, bit rate | TBD |
| End-to-end latency | Time from message submission to verified output | Message length | TBD |
| Signal strength | Analog photodetector reading or optical power meter | Distance, alignment | TBD |
| Ambient light interference | Change in delivery ratio from dark to bright conditions | Light level in lux | TBD |
| Alignment tolerance | Largest angular or sideways offset before packets are lost | Distance | TBD |
| Power consumption | Average current × supply voltage, per board | Idle and transmitting | TBD |

### Underwater optical link

| Metric | How it will be measured | Result |
| :--- | :--- | :---: |
| Communication distance | Longest distance that meets the packet delivery target | TBD |
| Optical attenuation | Loss of received power with distance, by wavelength | TBD |
| Water turbidity | Turbidity meter reading (NTU) alongside link performance | TBD |
| Receiver sensitivity | Lowest received power at a target bit error rate | TBD |
| Beam alignment | Tolerated offset in still and moving water | TBD |
| Environmental conditions | Temperature, salinity, depth and ambient light for each test | TBD |

<details>
<summary><b>Test log template</b></summary>

<br>

| Date | Firmware version | Medium | Distance | Bit rate | Light or water conditions | Packets sent | Packets valid | Notes |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| TBD | TBD | Air | TBD | TBD | TBD | TBD | TBD | |

</details>

## Application areas

These are potential applications that motivate our work. LumiLink has no commercial deployments.

| Area | Potential value |
| :--- | :--- |
| Underwater exploration and research | Lower-cost access to underwater video and measurements |
| Underwater infrastructure inspection | Visual checks of structures such as piers, dams and pipelines with less reliance on divers |
| Marine robotics | A compact platform for testing sensors, control and communication |
| Autonomous underwater vehicles | Faster short-range data transfer without surfacing or connecting a cable |
| Industrial monitoring | Data links where cables are impractical or radio use is restricted |
| Secure short-range communication | A narrow, line-of-sight beam combined with planned encryption |
| Machine-to-machine communication | Direct links between robots that do not occupy radio spectrum |
| Terrestrial optical networks | Point-to-point links between fixed locations with a clear line of sight |
| Satellite and space communication | A long-term research interest in optical links beyond Earth |

## Technology stack

**Current and explored**

![C / C++](https://img.shields.io/badge/C_/_C++-0A1628?style=flat-square&logo=cplusplus&logoColor=48CAE4)
![Arduino IDE](https://img.shields.io/badge/Arduino_IDE-0A1628?style=flat-square&logo=arduino&logoColor=48CAE4)
![ESP32](https://img.shields.io/badge/ESP32-0A1628?style=flat-square&logo=espressif&logoColor=48CAE4)

| Area | Technologies |
| :--- | :--- |
| Embedded systems | ESP32, GPIO communication, serial communication |
| Optical hardware | Laser modules, LM393 light detection |
| Communication | Optical wireless communication, binary communication, Manchester encoding |
| Signal handling | Digital signal processing, preamble synchronization, checksum verification |
| Hardware development | Electronics and prototyping |

**To be explored**

![Python](https://img.shields.io/badge/Python-3B4A5C?style=flat-square&logo=python&logoColor=white)
![OpenCV](https://img.shields.io/badge/OpenCV-3B4A5C?style=flat-square&logo=opencv&logoColor=white)
![ROS 2](https://img.shields.io/badge/ROS_2-3B4A5C?style=flat-square&logo=ros&logoColor=white)

| Area | Technologies |
| :--- | :--- |
| Perception | Computer vision, underwater imaging |
| Intelligence | Machine learning, AI-based automation |
| Robotics | Robotics control systems, sensor fusion, autonomous navigation |

## Hardware

**Current laser communication prototype**

| Component | Purpose | Development status |
| :--- | :--- | :--- |
| ESP32 (two boards) | Encoding and laser control on one side, decoding on the other | 🟢 In use |
| Laser transmitter | Sends data as pulses of light | 🟢 In use |
| LM393 light sensor | Converts received light into a digital signal | 🟢 In use |
| Power supply | Powers both boards and their modules | 🟢 In use |
| Jumper wires | Connect the modules for prototyping | 🟢 In use |

**Planned ROV and underwater optical system**

| Component | Purpose | Development status |
| :--- | :--- | :--- |
| Thrusters | Propulsion and maneuvering | 🔵 Planned |
| Motor drivers / ESCs | Control thruster speed and direction | 🔵 Planned |
| Waterproof enclosure | Protects electronics from water and pressure | 🔵 Planned |
| Underwater camera | Live video for piloting and inspection | 🔵 Planned |
| Sensors | Depth and orientation measurement | 🔵 Planned |
| Optical receiver | Detects weak light signals underwater | 🟣 Research |

"Planned" means identified in the design. It does not mean purchased or integrated.

## Repository structure

This is the proposed layout. Folders will be added as each area of work is published.

```text
LumiLink/
├── README.md
├── LICENSE
├── Laser_Communication/
│   ├── Transmitter/
│   ├── Receiver/
│   ├── Protocol/
│   └── Documentation/
├── Underwater_ROV/
│   ├── Electronics/
│   ├── Firmware/
│   ├── Motor_Control/
│   ├── Sensors/
│   └── Documentation/
├── Optical_Communication/
│   ├── Research/
│   ├── Architecture/
│   └── Experiments/
├── Diagrams/
├── Images/
└── Research/
```

## Contributing

We welcome contributions and technical criticism, particularly in these areas:

- **Optics and photonics:** detectors, filters, wavelength selection and beam alignment.
- **Embedded systems:** timing recovery, packet protocols and error correction.
- **Marine and mechanical engineering:** enclosures, sealing, buoyancy and thruster layout.
- **Robotics and AI:** control systems, navigation and underwater vision.
- **Testing:** repeatable experiments in air and water.

To contribute, open an issue describing the problem or proposal, then submit a pull request that covers one change. Include the hardware used and test conditions with any performance result.

## Contact

LumiLink is interested in speaking with incubators, research institutions, investors and engineers, especially those who can offer optical lab access, water-testing facilities or mentorship.

**Ashad Ikram**, Founder · [github.com/Ashadikram](https://github.com/Ashadikram)

<!-- Add a public contact email here before sharing this page with investors or incubators. -->

## References

[^1]: Espressif Systems, [ESP-IDF Programming Guide: GPIO & RTC GPIO (ESP32)](https://docs.espressif.com/projects/esp-idf/en/release-v5.2/esp32/api-reference/peripherals/gpio.html).
[^2]: H. Kaushal and G. Kaddoum, "Underwater Optical Wireless Communication," *IEEE Access*, vol. 4, pp. 1518–1547, 2016. [doi:10.1109/ACCESS.2016.2552538](https://doi.org/10.1109/ACCESS.2016.2552538)
[^3]: Z. Zeng, S. Fu, H. Zhang, Y. Dong and J. Cheng, "A Survey of Underwater Optical Wireless Communications," *IEEE Communications Surveys & Tutorials*, vol. 19, no. 1, pp. 204–238, 2017. [doi:10.1109/COMST.2016.2618841](https://doi.org/10.1109/COMST.2016.2618841)
[^4]: G. Schirripa Spagnolo, L. Cozzella and F. Leccese, "Underwater Optical Wireless Communications: Overview," *Sensors*, vol. 20, no. 8, 2261, 2020. [doi:10.3390/s20082261](https://doi.org/10.3390/s20082261)
