# Compost Monitor

A small solar thermometer for a compost heap or bin that you can print and build yourself. A pipe holds its probe in the hot core, and the electronics stay outside in the air. It tells you when the heap is too hot, and when it has cooled and wants turning. It reports by LoRa to a [home receiver](https://github.com/boodskap/lora-receiver) or to a LoRaWAN gateway.

![The compost monitor in a heap, with the probe in the hot core](docs/images/hero.png)

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes. Companies are welcome to take it further: see [To make this a product](#to-make-this-a-product).

## What it does

- **Shows the core temperature** every half hour, and the highest of the last 24 hours.
- **Says when to turn the heap.** Once a heap has been working and then cools below 40 °C, you get a warning. It ends when the heap warms up again, or after three days if it does not.
- **Warns when it is too hot**, above 65 °C, because heat like that harms the microbes that do the work.
- **Is made for hot, wet compost.** The probe stands dry inside a hot-water pipe with a cemented cap. No metal and no electronics touch the compost.
- **Says when the probe fails**, and never sends a made-up temperature.
- **Runs on sunlight.** A 68 × 37 mm solar panel charges a 500 mAh lithium battery inside.
- **Works with the home receiver or LoRaWAN.** You can switch it later without opening it. Either way, the readings can go on to [Boodskap](https://boodskap.io), an IoT platform.

```mermaid
flowchart LR
  P[Probe in the heap] -- cable in the pipe --> A[Solar case]
  A -- LoRa --> R[Home receiver]
  A -. or LoRaWAN .-> G[Gateway and network server]
  R --> D[Display and web page]
  R -- home Wi-Fi --> S[Boodskap]
  G --> S
```

## Contents

[How it works](#how-it-works) · [How it fits together](#how-it-fits-together) · [Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Assembly](#assembly) · [In the heap](#in-the-heap) · [Setting it up](#setting-it-up) · [LoRaWAN](#using-a-lorawan-gateway) · [Battery](#battery-life) · [Limits](#limits-and-cautions) · [Packaging](#packaging) · [To make this a product](#to-make-this-a-product)

## How it works

Compost is hot, wet and slightly corrosive, and cheap probes often leak where the cable enters the steel. So the probe never meets it. It stands inside a length of **CPVC hot-water pipe**, closed at the bottom with a bought cap and solvent cement. That joint keeps the water out. The printed tip only parts the compost, so a crack in it does no harm.

The probe can be drawn out and replaced. The plastic makes it follow slowly, which does not matter here, because a heap changes over hours.

A new heap is cool, and that is no reason for a warning. So the monitor first waits until the core has stayed at least 5 °C above the lower limit for six hours. Only then does it count as working, and only a working heap can get the "cooled" warning.

## How it fits together

![Cutaway of the compost monitor in a heap, with its parts named](docs/images/cutaway.png)

![Exploded view of the compost monitor with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model, with the pipe at 300 mm instead of 500 mm so that everything fits. The probe's cable, the wires and the screws are left out, and small details on the bought boards are simplified.

## Parts and cost

The electronics cost about **₹2,040**, plus about ₹830 for the pipe, printing and assembly, so about **₹2,870** in all. Prices are before delivery, seen in December 2026, so check them before you order. The [receiver](https://github.com/boodskap/lora-receiver#parts-and-cost) costs about ₹3,100 and serves up to 64 sensors.

| Part | Qty | About ₹ |
|---|---|---|
| **Electronics** | | **2,042** |
| Seeed XIAO nRF52840 with Wio-SX1262 kit, antenna included ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1 | 1,519 |
| DS18B20 waterproof probe, 6 × 50 mm steel tip, 1 m cable ([Robocraze](https://robocraze.com/products/ds18b20-waterproof-digital-thermometer-sensor-probe)). Other brands cost up to ₹350 | 1 | 64 |
| LiPo cell 503035, 3.7 V 500 mAh, with protection board (price of a similar cell) | 1 | 299 |
| JST plug and socket with wires, 2-pin ([Probots](https://probots.co.in/jst-sm-2-pin-connector-pair-15cm-wire.html)) | 1 | 39 |
| Solar panel, 5 V 60 mA, 68 × 37 mm ([iFuture](https://ifuturetech.org/product/0-3w-5v-60ma-solar-panel-with-wire/)) | 1 | 75 |
| KSD9700 heat switch, 40 °C, normally closed ([iFuture](https://ifuturetech.org/product/ksd9700-250v-5a-plastic-thermostatic-temperature-switch-nc-40-c/)) | 1 | 25 |
| 1N5819 Schottky diode ([Quartz Components](https://quartzcomponents.com/products/1n5819-shottky-barrier-diode)) | 1 | 3 |
| 1N4733A zener diode, 5.1 V 1 W ([pack of 5](https://www.electroncomponents.com/5V1-Zener-Diode-1W-IN4733)) | 1 | 15 |
| 4.7 kΩ resistor | 1 | 3 (est.) |
| **Pipe, printing and assembly** | | **about 830 (mostly est.)** |
| CPVC hot-water pipe, 15 mm (½ inch), SDR 11, IS 15778. You need 500 mm, but shops usually sell 3 m, enough for five or six monitors | 1 | 180 |
| CPVC end cap for it ([Industrybuying](https://www.industrybuying.com/astral-FAM125650/), sold in packs; a plumbing shop sells one) | 1 | 13 |
| CPVC solvent cement, smallest tin | 1 | 60 |
| ASA filament, about 115 g | | 125 |
| Clear two-part epoxy, 26 g ([Paint N Hardware](https://paintnhardware.com/epoxy-adhesives/950-araldite-klear-26g.html)) | 1 | 135 |
| Stainless screws, M2.5 × 10 mm: 4 countersunk and 4 pan head. M2.5 × 14 mm pan head: 3, for the tray. M2.5 × 8 mm pan head: 2, for the pipe. M2.5 × 12 mm countersunk with nuts: 4 | | 120 |
| Neutral-cure silicone, foam tape, soft foam, insulating tape, cable ties, thin wire | | 200 |

Ask for **CPVC**, which is cream-coloured and made for hot water. Ordinary white or grey uPVC pipe goes soft in a hot heap.

## Printing

Print [`00_fit_gauge_print_first.stl`](hardware/stl/00_fit_gauge_print_first.stl) before anything else. The pipe should slip through the small hole and the cap through the large one, both with a little play. The pipe's size, 15.8 to 16.0 mm, comes from the Indian standard. **The cap's 21.5 mm is our guess**, and caps differ between makers. If yours does not fit, set `d` in [`cap.part.txt`](hardware/source/cap.part.txt), and the tip follows.

The files in [`hardware/stl`](hardware/stl) already lie the right way up, and nothing needs supports. [`all_printed_parts.3mf`](hardware/all_printed_parts.3mf) holds a whole set, without the gauge.

| File | Copies | Walls, infill | |
|---|---|---|---|
| `pipe_socket` | 1 | 6, 60% | Holds the pipe under the case |
| `probe_tip` | 1 | solid | Stands on its narrow open end, so give it a brim |
| `steam_collar` | 1 | 4, 30% | Slides on the pipe |
| `case_base`, `sunshade` | 1 each | 4, 30% | The solar case, shared with other sensors |
| `hood` | 1 | 4, 20% | |
| `tray` | 1 | 3, 40% | |
| `spacer_print_4` | 4 | solid | |
| `wire_sleeve` | 1 | solid | |

Use **ASA** with a 0.4 mm nozzle and 0.2 mm layers. It stands the sun, and it stays firm at the heat of a heap. PETG gets soft at about 80 °C, which is too close for the tip, and PLA fails much earlier. For changes there are [a STEP file](hardware/compost_monitor.step) and the [parametric source](hardware/source).

## Wiring

The diagram is also in [a PDF](docs/wiring_diagram.pdf) for printing.

![Wiring diagram with every part named](docs/images/wiring.png)

| From | To |
|---|---|
| Panel + | Heat switch, first leg |
| Heat switch, second leg | 1N5819, plain end |
| Heat switch, second leg | 1N4733A zener, striped end |
| 1N5819, striped end | XIAO 5V |
| 1N4733A zener, plain end | GND |
| Panel − | GND |
| Battery +, through the plug | XIAO BAT+ pad |
| Battery −, through the plug | XIAO BAT− pad |
| Probe VDD, usually red | XIAO 3V3 |
| Probe GND, usually black | GND |
| Probe data, usually yellow | D0 |
| 4.7 kΩ resistor | Between D0 and 3V3 |

**Cut pin D0 before you join the two boards.** By Seeed's board files, the radio board has a 10 kΩ resistor from D0 to 3V3 and a small button from D0 to GND. Pressing that button would cut off the probe's reading. We have not measured this on a real board.

1. Hold the XIAO with its USB socket at the top. D0 is the first pin on the left. Cut it flush with its black strip, so that it cannot enter the radio board. If the strip is not soldered yet, pull that one pin out of it instead.
2. Solder the battery lead to the BAT pads under the XIAO, because the radio board covers them later.
3. Solder the wire for D0 to the XIAO itself, and join the boards.
4. Check with a meter, with no battery, no USB and nothing else on that wire yet: there must **not** be about 10 kΩ between D0 and 3V3. If there is, the pin still touches the radio board.
5. Now connect the 4.7 kΩ resistor, the probe and the rest.

The radio board uses D1 to D5 and D8 to D10, so leave those free. Some probes have other wire colors, so check the seller's page.

## Circuit board

The pictures of the board are [at the top of this page](#compost-monitor).

This board can replace the wiring above. The radio boards are the same bought ones, simplified in the pictures, and the program does not change. The probe plugs in.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/compost_monitor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

Everything is in [`hardware/pcb`](hardware/pcb): the KiCad 9 project, [the schematic](hardware/pcb/fabrication/compost_monitor_schematic.pdf), [the files for the board maker](hardware/pcb/fabrication/compost_monitor_gerbers.zip), [the parts list](hardware/pcb/fabrication/compost_monitor_parts_list.csv) and the placement file. Order 2 layers, 1.6 mm, with a lead-free finish. Fill in the shop's part numbers yourself, and check each part's direction in the maker's preview. The board and its small parts are not in the cost table above, because we have not asked for prices.

**What differs from the wiring above**

- The board has a transistor (Q1) that protects the XIAO from a reversed battery. Check the plug with a meter all the same.
- The XIAO's D0 does not reach the radio board, so there is no pin to cut. The 4.7 kΩ resistor is on the board (R2). Never plug the two radio boards onto each other here.
- Small capacitors sit at the radio board and at the probe's plug.
- A surge protection chip (U3, USBLC6-2SC6) sits right at the probe's plug. It is meant to take static and the spikes that distant lightning puts on the cable. It does not help against a direct or near strike. Behind it are 47 Ω in the probe's supply (R4) and 100 Ω in its data line (R3). The hand wiring does not have it.

| Plug | Type | Wires |
|---|---|---|
| BATTERY | JST PH, 2 pins | + and − of the cell. The plug pair in the parts list above is another type |
| SOLAR | JST XH, 2 pins | + and − of the panel |
| HEAT SW | JST XH, 3 pins | Heat switch on the outer two, either way round |
| PROBE | JST XH, 4 pins | V to VDD (usually red), D to data (usually yellow), G to GND (usually black). The fourth stays empty |

**Building it**

1. Solder the small parts, or have the board maker do it, then the sockets.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Plus and minus are marked on the XIAO and on the board. Put the XIAO on with the wires through the two inner holes. Check that they touch nothing else, solder the 14 pins and the two wires.
3. Solder two rows of 7 pins for the LoRa board. Plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. **Cut every pin and wire below the board to 2 mm or less.** Two of the tray's steel screws are right under the board, with only about 0.3 mm to spare.
5. Lead the probe's wires through the pipe socket and the case base first, and fit the plug to them afterwards. It does not go through the hole.
6. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
7. Power it from USB first, without the battery, and load the program. Then unplug USB, check the battery's polarity, and plug it in.

**Putting it into the case**

1. When the tray is screwed down, stick insulating (Kapton) tape over its three screw heads.
2. Lay the board on the tray on 2.5 mm foam tape that does not conduct. Put no screws there, because the battery is right below. The tray's cable tie slots do not fit this board, so leave them empty. Coil the spare cable beside the board, and hold it with tape.
3. Stick a pad of soft foam, about 10 × 12 mm and 7 mm thick, on the flat top of the LoRa board, between its two rows of pin tips and at the end away from its button. The closed hood then keeps the board down. In the 3D model the gap there is 5.7 mm. Measure yours, and take foam that is 1 to 1.5 mm thicker.

The board needs the hood from this repository in its present height (38.4 mm as printed). The first one, from before 11 PM India time on 25 December 2026, was 3 mm lower. Measure your kit before you order: the height of the LoRa board's sockets and the length of its pins are our estimates.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0** and **OneWire**.
3. Open `firmware/compost_monitor`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly. Do that too when the solar panel is plugged in: to save power the sensor turns its USB part off in the sun, and looks for a computer only every ten minutes. Or unplug the panel first.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

Every sensor gets this same program: each one takes its own number from its chip. The receiver needs its version from December 2026 or later to show this monitor's names.

## Assembly

Test everything on the table first: with the probe in your hand, the receiver should show it getting warmer. Then build it.

**The pipe**

1. Cut 500 mm of pipe square, and clean the edges inside and out. For a deeper or shallower heap, any length from 300 to 700 mm works with the probe's 1 m cable.
2. Slide the **steam collar** on now, wide side toward the cap. It does not pass over the cap or the socket later.
3. Cement the **cap** on as the cement's tin says. Work in fresh air, away from flames, with gloves. Let it cure for a day.
4. **Test the seal.** Stand the capped end in a bucket of hot tap water for an hour, with the open end in the air. Dry the outside, then push a strip of tissue down to the bottom. If it comes up damp, cut the end off and start again.
5. Glue the **printed tip** over the cap with epoxy.
6. Glue the open end into the **pipe socket** with epoxy, right up to its stop. Keep glue out of the cable's hole. When it has cured, drill the pipe 2.1 mm through the two small holes in the socket, and drive an M2.5 × 8 mm screw into each. They hold the pipe if the glue ever lets go. Longer screws would stick out inside, where the probe has to pass and its cable could be cut. Feel inside for sharp points and file them off.

**The case**

7. Lower the probe through the hole in the top of the socket until its steel stands on the bottom of the pipe. Close the hole around the cable with a plug of foam and a little silicone, so that no damp air moves up into the case. Lead the wires up through the case base.
8. Put a ring of silicone on the socket's plate, and screw the case base to it with four countersunk M2.5 × 10 mm screws from below.
9. **Finish all soldering before the battery goes into the case.** Strap the radio boards to the tray through the two cable tie slots beside them, and wire them on the table, probe included. If you have to change the plug on the cell, cut and join one wire at a time, so that its two wires can never touch.
10. Tape the battery to the base with the heat switch touching it. Screw the tray over them with the three **M2.5 × 14 mm** screws. Shorter ones barely grip, and the boards could then shift onto the battery. Coil the spare cable beside the boards and hold it with foam tape. The other two tie slots, at the cable's end of the tray, are blocked by the battery bay, so leave them empty. Stick the antenna flat inside the hood's long wall.
11. Screw the sunshade to the hood through the spacers, with the M2.5 × 12 mm screws and nuts, bond in the panel, and seal its edge, the wire sleeve and the screws with silicone.
12. **Check the battery's plus and minus with a meter before you plug it in.** Battery plugs are sold with either wire order, and the wire colors can mislead. Plus must meet the lead from the XIAO's BAT+ pad. The wrong way round can destroy the board and overheat the battery.
13. Plug in the battery and close the hood with four screws.

## In the heap

- **Make the hole first**, with a rod or a garden stake. Then push the monitor in **by its pipe, never by the case**.
- Aim for the middle of the heap. With the 500 mm pipe the tip sits about 38 cm deep, and the case about 15 cm above the heap.
- Let the collar lie on the heap. It turns steam away from the case, and it sinks along as the heap settles.
- **In a bin with a lid**, drill a 30 mm hole. The tip goes through it, and the collar covers it.
- Turn the panel toward the midday sun. Under a tree or a roof the panel gives little, so plan to charge by USB now and then.
- Take it out before you turn the heap. Pull at the pipe. The part that was in the heap is hot and dirty, so wear gloves.

Leave it two hours before you trust the reading.

## Setting it up

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The monitor has its own card there.
2. Open the card's settings and give it a name. These settings belong to the monitor:

| Setting | At first | What it does |
|---|---|---|
| **Too warm above** (`high_c`) | 65 °C | Warns above this. 125 turns it off |
| **Too cold below** (`low_c`) | 40 °C | A heap that was working and falls below this wants turning. −40 turns it off |
| **Warn after** (`alarm_delay_min`) | 120 minutes | It must last this long first, 1 to 720 |
| **Time between readings** (`period_s`) | 1800 s | How often it measures and reports |

These limits are a starting point. [Cornell's fact sheet](https://compost.css.cornell.edu/Factsheets/FS5.html) puts the fastest decomposition at 32 to 60 °C, and says that most microbes cannot survive above 60 °C. A small heap may never get past 45 °C and still make good compost. Then set the lower limit to 30.

It reports:

| Name | Meaning |
|---|---|
| `temperature_c` | The core of the heap |
| `alarm` | yes when it is too hot, or when it has cooled and wants turning. The temperature shows which |
| `sensor_fault` | yes when the probe does not answer. The temperature is then left out |
| `warmest_c` | The highest of the last 24 hours |
| `battery_mv`, `charging`, `battery_low` | Its battery |

The receiver can pass these on to Boodskap, where each becomes a Signal. Its README says how.

### Settings over USB

Connect the sensor by USB and open the Arduino IDE's Serial Monitor at any speed, with line ending "New Line". Type `help` for the commands and `show` for the settings, for example `set low_c 35`. Close the Serial Monitor and the sensor starts again with them. After any restart it has to see six warm hours again before it can say that the heap has cooled.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The home receiver is not a LoRaWAN gateway. The firmware is set to India's IN865 band. For another country, change `LORAWAN_REGION` in `config.h`, and check that your antenna and the home receiver's frequency are allowed there.

1. Connect the sensor by USB as [above](#settings-over-usb) and type `show` to see its DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks. It gives the same names as the table above.
3. To pass readings on to Boodskap, follow the LoRaWAN steps in your Boodskap Space.

A sensor that has its keys can also be moved from the receiver's web page. If it cannot join in six tries, it comes back to the receiver by itself.

Settings can be changed with a downlink on port 1. The monitor takes it after its next reading.

| JSON, with the formatter | Bytes | What it does |
|---|---|---|
| `{"high_c": 70}` | `00 26 8C 01` | Too hot above 70 °C |
| `{"low_c": 35}` | `00 27 46` | Wants turning below 35 °C |
| `{"alarm_delay_min": 240}` | `00 1A E0 03` | Warn after four hours |
| `{"period_minutes": 60}` | `00 01 A0 38` | Minutes between readings, 1 to 720 |
| `{"link": "receiver"}` | `02` | Go back to the home receiver |

## Battery life

**This is an estimate. Nothing has been measured.** With the home receiver and a report every half hour, the monitor should use about 3 mAh a day, nearly all of it for the radio board. A measurement takes 1.5 mA for less than half a second. A 500 mAh cell would then last **several months without sun**. LoRaWAN over a long distance uses more. Below 3.55 V it reports only once an hour, and below 3.3 V it stops until it is charged.

## Limits and cautions

- **Not a fire alarm.** Very large or dry heaps can heat up until they smoulder. This measures one spot, and only every half hour.
- **Not proof that compost is hygienic.** Rules on killing germs and weed seeds ask for a certain heat over days, everywhere in the heap. One probe cannot show that.
- **One spot only.** A heap can be 20 °C cooler a hand's width away.
- **Accuracy.** The DS18B20's maker states ±0.5 °C from −10 to 85 °C. Many probes sold cheaply hold copies of the chip. Check yours in melting ice, which should read about 0 °C. The pipe leads a little heat upward, so in a shallow heap it may read low.
- **The epoxy on the tip** may soften in the hottest heaps. If the tip comes off, the pipe should stay tight, but look for the tip in the compost.
- **Strength.** In a computer estimate, a sideways knock of 20 N on the case took the pipe to about a quarter of its breaking strength, and the printed socket to far less. That was at normal temperature, and CPVC is weaker when hot. Do not lean on it.
- **Battery.** Do not use a swollen, dented or unprotected cell. The heat switch acts only on solar charging, not on USB charging. With the hood off for USB, keep it dry.
- **The case** sheds rain but is not sealed against standing water. Do not bury it, and do not hose it.
- **Cooled warnings and restarts.** The monitor forgets that the heap was working when it restarts.
- **Privacy.** Readings to the home receiver are signed, so they cannot be forged without your key, but anybody in range can read them. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the compost monitor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 645 x 135 x 130 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

This design is free to take and improve. What we would do next:

**Test what is untested**

- Three months in a working heap, then open the pipe and look for damp and attack on the plastic.
- The reading against a calibrated thermometer beside it, at several depths.
- Pushing it in and pulling it out a hundred times.
- How warm the case gets above a steaming heap in the sun, and whether damp collects in it.
- Radio range, battery life, rain tightness and the heat switch on real units.

**Improve**

- Mould the pipe, cap and tip as one part, or use a stainless steel tube, which reacts faster and lasts longer.
- Put two or three sensors along the pipe, to show the heat at several depths.
- Learn each heap's own pattern in place of fixed limits, and tell "too hot" and "turn it" apart with their own names.
- Add oxygen or moisture, which say more about why a heap has cooled.
- Have the circuit board reviewed, made and tested. The step after that is one board with its own certified radio module.
- Seal the case with a gasket and a vent.
- Test the protection of the probe's line against static from the long cable (U3 on the circuit board).
- Give every unit its own radio key at the factory.

**Standards and approvals to look at** (named as a starting point, we have not checked the design against them)

- Compost: the time and temperature rules where it is sold, such as 40 CFR Part 503 in the United States, if the readings are to be used as a record.
- Radio: equipment type approval (WPC ETA) in India, CE under the Radio Equipment Directive in Europe, FCC in the United States.
- Battery: IEC 62133-2 (IS 16046 in India) and UN 38.3 for transport.
- Case: IEC 60529 for the IP rating.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/compost_monitor`](firmware/compost_monitor) | The program. `compost_monitor.ino` and `compost_logic.h` are about compost. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, and the design's source |
| [`hardware/pcb`](hardware/pcb) | The circuit board: KiCad project, files for the board maker, schematic |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib) and [OneWire](https://github.com/PaulStoffregen/OneWire), which have MIT-style licenses too. The 3D models of standard parts in the circuit board's STEP file come from [KiCad's library](https://gitlab.com/kicad/libraries/kicad-packages3D) (CC BY-SA 4.0, with an exception for designs).
