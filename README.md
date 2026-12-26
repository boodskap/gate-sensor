# Gate Sensor

A small solar sensor for a garden or driveway gate that you can print and build yourself. It tells you at once when the gate opens or shuts, and warns when it was left open. It is made with steel gates in mind.

![The solar case on a bracket near the top of a steel gate post, with the contact and its magnet lower down on the post and the gate](docs/images/on_a_gate.png)

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.

## What it does

- **Tells you when the gate opens and shuts,** normally within a few seconds.
- **Warns when it was left open,** after five minutes at first. You can choose another time, or none.
- **Counts the openings,** so a visit is not lost if the receiver was off for a while.
- **Runs on sunlight.** By our calculation the battery alone lasts about [seven months](#battery).
- **Stays calm in the wind.** A gate that rattles all night sends a report every five minutes, not every few seconds.
- **Uses the home receiver or LoRaWAN.** It reports to the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform, or to a LoRaWAN gateway. You can switch later without opening it.

```mermaid
flowchart LR
  M[Magnet on the gate] --> C[Contact on the post]
  C -- cable --> S[Solar case]
  S -- LoRa --> R[Home receiver]
  S -- LoRaWAN --> G[Gateway and network server]
  R -- home Wi-Fi --> B[Boodskap]
  G --> B
```

> [!CAUTION]
> This is a convenience, not a burglar alarm, and it must not be relied on to keep a child or a pet away from a road or a pool. It must not control or stop a motor gate either. A magnet can fool it, and a message can be late or lost.

## Contents

[How it fits together](#how-it-fits-together) · [Metal gates](#metal-gates) · [Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Putting it together](#putting-it-together) · [Fitting it to the gate](#fitting-it-to-the-gate) · [Setting it up](#setting-it-up) · [LoRaWAN](#using-a-lorawan-gateway) · [Battery](#battery) · [Limits](#limits) · [Packaging](#packaging) · [To make this a product](#to-make-this-a-product)

## How it fits together

![Cutaway of the gate sensor on a steel gate post: the open case on its bracket, with the wired contact below it on the post and the magnet beside it on the gate](docs/images/cutaway.png)

![Exploded view of the gate sensor with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified. The contact is drawn close to the case, and may also go lower down. The antenna is not shown: it sits in the front wall, which is cut away here.

## Metal gates

Steel disturbs both the radio and the magnet, so two printed parts keep them away from it.

**The radio.** An antenna right in front of metal loses much of its range. The post bracket holds the case off the post, so that the antenna, inside the case's far wall, is about 85 mm from the steel. That is close to a quarter of the radio's wavelength (346 mm at 865.4 MHz), where a metal plate behind an antenna does the least harm. This is a rule of thumb, and we have not measured it.

![Section through the case and bracket: the antenna in the wall away from the post, about 85 mm from the steel, and the cable in a loop](docs/images/metal_post.png)

- Turn the case's far side toward the receiver if you can. The post shades the radio behind it.
- Fit it near the top of the post. Do not put it in a hollow post, behind sheet metal, or on the moving gate.
- Try the place with the case in your hand before you drill. The receiver's page shows the signal.

**The magnet.** Steel right behind a magnet or its switch draws the field away. One maker of alarm contacts, GRI, [rates one of its contacts](https://www.maglocks.com/gri-29a-w-surface-mount-door-contact.html) for a gap of 1 inch, but only 5/8 inch on steel. So count on about half of the distance that the seller states. Two things help:

- A **wide-gap metal contact**, sold for roller shutters, in place of a small door contact. Gates also sag and shake more than doors.
- A **printed pad** under each half, which keeps it 10 mm off the steel. Stack two if that is not enough.

Aluminium, wood and masonry do not disturb the magnet. The pads are still handy there for bringing both halves to one height.

## Parts and cost

About **₹2,940** for one hand-wired sensor, before delivery. Prices were seen on Indian shops' pages in December 2026, and those marked "est." are our estimates. The home receiver is separate and costs about ₹3,100. One receiver serves all your sensors.

| Part | About ₹ |
|---|---|
| Seeed XIAO nRF52840 with Wio-SX1262 radio and antenna, sold as a kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1,519 |
| Magnetic contact for roller shutters: wired, metal body, "NC", sold for a gap of 40 to 50 mm ([IndiaMART](https://m.indiamart.com/proddetail/rolling-shutter-sensor-22582916848.html)). ₹210 and tax. Other sellers ask ₹650 to ₹2,000 | 250 |
| LiPo cell 503035, 3.7 V 500 mAh, with protection board (price of a similar cell) | 299 |
| JST plug and socket with wires, 2-pin ([Probots](https://probots.co.in/jst-sm-2-pin-connector-pair-15cm-wire.html)) | 39 |
| Solar panel, 5 V 60 mA, 68 × 37 mm ([iFuture](https://ifuturetech.org/product/0-3w-5v-60ma-solar-panel-with-wire/)) | 75 |
| KSD9700 heat switch, 40 °C, normally closed ([iFuture](https://ifuturetech.org/product/ksd9700-250v-5a-plastic-thermostatic-temperature-switch-nc-40-c/)) | 25 |
| 1N5819 Schottky diode ([Quartz Components](https://quartzcomponents.com/products/1n5819-shottky-barrier-diode)) | 3 |
| 1N4733A zener diode, 5.1 V 1 W ([pack of 5](https://www.electroncomponents.com/5V1-Zener-Diode-1W-IN4733)) | 15 |
| Resistor 1 kΩ | 2 (est.) |
| About 460 g of ASA filament, with both brackets | 460 (est.) |
| Stainless screws: M2.5 × 10 mm pan head (4, for the hood); M2.5 × 14 mm, 4 countersunk (bracket) and 3 pan head (tray); M2.5 × 12 mm countersunk with nuts (4, for the sunshade); M4 with nuts for the contact; 5 mm screws or two steel bands for the bracket | 130 (est.) |
| Two-wire outdoor cable, cable ties, neutral-cure silicone, foam tape, thin wire, heat-shrink tube | 120 (est.) |

For a first test on the table, an MC-38 door contact for [₹32](https://robocraze.com/products/mc-38-wired-magnetic-house-security-alarm-sensor-for-door-and-windows) works too.

## Printing

> [!TIP]
> Measure the contact, the solar panel and the battery cell before you print, because sellers do not state every size. The pads take contacts whose screw holes are 14 to 80 mm apart. If yours do not fit, change `length` and `slot_y` in [`contact_pad.part.txt`](hardware/source/contact_pad.part.txt), or drill the pad.

Print in ASA, which stands the sun, with a 0.4 mm nozzle and 0.2 mm layers. By our check nothing needs supports, and the files already lie the right way up. PLA softens on a hot gate.

| File in [`hardware/stl`](hardware/stl) | Copies | Walls, infill |
|---|---|---|
| `case_base`, `tray`, `hood`, `sunshade`, `wire_sleeve` | 1 each | 4, 30% |
| `spacer_print_4` | 4 | 4, 100% |
| `contact_pad_print_2` | 2, or 4 to stack them | 4, 40% |
| `post_bracket` | 1, for the side of a post or a wall | 8, 100% |
| `flat_bracket` | 1, in place of the post bracket, for the flat top of a masonry pillar | 6, 50% |

The two [`all_printed_parts`](hardware) 3MF files are ready-arranged plates with a complete set. They hold both brackets, so remove the one that you do not need. [`gate_sensor.step`](hardware/gate_sensor.step) is for changing the parts in a CAD program.

![The gate sensor's own parts: post bracket, two contact pads and the flat bracket](docs/images/new_parts.png)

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
| Gate contact, one wire | D7 through 1 kΩ |
| Gate contact, other wire | GND |

The radio board uses D1 to D5 and D8 to D10, so leave those free. The BAT pads are under the XIAO: solder that lead before the radio board covers them.

**The contact has to be closed while its magnet is near.** Sellers call this normally closed (NC) or normally open (NO), and do not agree on which is which, so check yours with a meter: it should beep with the magnet beside it, and be silent without. A cut or loose cable then reads as an open gate, and not as a shut one.

**For a gate with two leaves that open separately,** use two contacts in series, one for each leaf. The gate reads as open when either leaf is.

## Circuit board

The pictures of the board are [at the top of this page](#gate-sensor).

The board replaces the wiring above. The radio boards are the same bought ones, and the program does not change. You can still build the sensor by hand instead.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/gate_sensor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**What it adds to the hand wiring:** a transistor that keeps a reversed battery away from the XIAO, two small capacitors at the radio's supply, and a surge protection chip (U3, USBLC6-2SC6) right at the contact's plug. The chip is meant to take static and the spikes that distant lightning puts on the cable. It does not help against a direct or near strike.

| Plug | Socket on the board | What goes there |
|---|---|---|
| BATTERY | JST PH, 2 pins | The cell. Check its plus and minus with a meter all the same |
| SOLAR | JST XH, 2 pins | The panel |
| HEAT SW | JST XH, 3 pins | The heat switch, on the outer two pins |
| CONTACT | JST XH, 4 pins | One contact: pins 1 and 4. A gate with two leaves: one contact on pins 1 and 2, the other on pins 3 and 4 |

The files are in [`hardware/pcb`](hardware/pcb): a KiCad 9 project, a 3D model, and in [`fabrication`](hardware/pcb/fabrication) the files for the board maker, the parts list, the [schematic](hardware/pcb/fabrication/gate_sensor_schematic.pdf) and the [assembly drawing](hardware/pcb/fabrication/gate_sensor_assembly_drawing.pdf).

**To order,** send `gate_sensor_gerbers.zip`: 2 layers, 1.6 mm thick, lead-free finish. The parts list has no shop numbers, because we could not check them. The cost of the board is not in the table above.

**To put it together:**

1. Solder the small parts, or have the board maker do it. Then solder the four sockets.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Put the XIAO on with these wires through the two inner holes, plus to plus. Check that they touch nothing else, and solder the 14 pins and the two wires.
3. Solder two rows of 7 pins for the LoRa board, and plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Cut all pins under the board as short as you can, 2 mm at most. With a meter, check that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
5. Power it from USB first, without the battery, and load the program.
6. **Stick insulating (Kapton) tape over the steel heads of the tray's screws.** Two of them are under the board, and on the computer the nearest pins pass them by only about 0.3 mm. A pin that touches one could cause a short circuit.
7. Lay the board on the tray on 2.5 mm thick foam tape that does not conduct. There are no screws, because the battery is right below. Don't use cable ties: the tray's slots can't hold this board, and a tie over the battery would take the room it needs to swell.
8. Stick a pad of soft foam, about 10 × 15 mm, on the flat top of the LoRa board, between its two rows of pins and clear of the sunshade's nuts. The closed hood presses on it and keeps the board down. The pad must be 1 to 1.5 mm thicker than the gap between that surface and the hood's roof. By our sizes the gap is 5.7 mm, so use a pad about 7 mm thick, but measure yours. It should touch lightly.
9. Unplug the USB cable, check the battery's plus and minus with a meter, and plug it in.

The board needs the hood that is 41.4 mm high in the 3D design (38.4 mm as printed). Earlier files have a hood 3 mm lower, which is too tight. On the computer the board fits the case without touching anything. Measure your radio boards before you order, because the height of their sockets (8.5 mm) and their thickness (1.2 mm) are our estimates.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/gate_sensor`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly. Do that too when the solar panel is plugged in: to save power the sensor turns its USB part off in the sun, and looks for a computer only every ten minutes. Or unplug the panel first.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

The light on the XIAO blinks green once when the radio works, and red five times when it does not.

## Putting it together

First load the firmware and try everything on the table. **Finish all the soldering before the battery goes into the case.** If you have to change the plug on the battery, cut and join one wire at a time, so that the two never touch.

![Inside of the case: the tray with the radio, over the battery, on the post bracket](docs/images/inside.png)

1. Bring the contact's cable up through the bracket and the case base, before you solder it. If the contact's own cable is short, or its metal sleeve is thicker than the 6 mm hole, join a two-wire outdoor cable to it. Solder the joint and seal it with heat-shrink tube and silicone. Keep the whole cable under 2 m.
2. Screw the base to the bracket from below, with four countersunk M2.5 × 14 mm screws. On the post bracket, their heads sit 6 mm deep, and a long side of the case faces the post.
3. Lead the contact's cable up through the tray's opening, strap the two radio boards to the tray with a cable tie through the two slots beside them, and finish all the wiring with the battery out of the case and unplugged. Put another cable tie round the contact's cable alone, so that it cannot be pulled out. Leave the two slots at the other end of the tray empty, because they are over the battery.
4. Tape the battery to the base with the heat switch touching it, then screw the tray over them with three **M2.5 × 14 mm** screws. Shorter ones barely grip, and the boards could then shift onto the battery.
5. Stick the antenna flat inside the hood, on the long wall that will be **away from the post**.
6. Screw the sunshade to the hood through the spacers, with four countersunk M2.5 × 12 mm screws and nuts, and lead the panel's wires down through the sleeve. Bond in the panel, and seal its edge, the sleeve and the screws with silicone.
7. **Check the battery's plus and minus with a meter before you plug it in.** They must match the plus and minus of the XIAO's battery wires, because JST plugs are sold with either wire order, and the wrong one can destroy the board. If they are swapped, change the wires in the plug one at a time, so that the bare ends never touch. Then plug in the battery and close the hood with four M2.5 × 10 mm screws. Do this before the bracket goes on the post: a thin screwdriver reaches the two back screws through the two holes in the post bracket's plate. Seal the cable's hole from below.

## Fitting it to the gate

1. **Choose the post where the gate shuts,** not the hinge side. The case and the wired contact go on the post, and the magnet on the gate, so that no cable has to move.
2. **Fix the bracket** near the top, where the panel gets sun for some hours a day and people do not knock against it. Use four 5 mm screws, or two steel bands up to 13 mm wide around the post, one through the upper slots and one through the lower. Use both bands, never one. The channel in its back is for round pipes from 48 mm. On a masonry pillar with a flat top, use the flat bracket.
3. **Fix the two pads** level with each other, with the gate shut: the switch on the post and the magnet on the gate. Turn one around, so that both slots are near the gap. Use countersunk 5 mm screws at their ends, or bands or cable ties round a bar. Paint the holes that you drill in steel, against rust.
4. **Fix each half of the contact** to its pad with M4 screws through the slots. The nuts slide in the channel behind and cannot turn, so slip them in before you fix the pad.
5. **Set the gap.** With the gate shut, the two halves should be apart by no more than half of what the seller states. For a contact sold for 40 mm, that is 20 mm at most. They must never hit each other, also when the gate sags or slams.
6. Tie the cable to the bracket and the post so that it **hangs in a loop below the case**. Rain then drips off the loop.
7. Open and shut the gate a few times and look at the receiver's page. Push and pull the shut gate as the wind would. It must stay shut on the page. If it does not, move the halves closer, or fix the latch.

A **sliding gate** works the same way: put the magnet at the end that meets the post, and check that nothing catches as it passes.

## Setting it up

Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The sensor has its own card there. Open the card's settings to give it a name.

It reports at once when the gate opens or shuts or was left open, and otherwise every hour to show that it still works:

| Name | Meaning |
|---|---|
| `open` | whether the gate is open |
| `left_open` | whether it has been open for too long. The receiver warns when this says yes |
| `count` | how often it was opened since the sensor was started |
| `battery_mv`, `charging`, `battery_low` | its battery |

If the gate moves very often, twelve reports go out at once and after that one every five minutes. The next report always has the latest state and the full count, and the left-open warning does not wait. These numbers are in [`report_pace.h`](firmware/gate_sensor/report_pace.h).

### Settings

| Name | First value | Meaning |
|---|---|---|
| `period_s` | 3600 | Time between reports when nothing happens |
| `door_delay_min` | 5 | Minutes until it warns about an open gate, 0 for no warning |

Change them on the receiver's web page, over LoRaWAN, or by USB: connect the XIAO, open the Arduino IDE's Serial Monitor with line ending "New Line", and type `help`. Closing the Serial Monitor starts the sensor again. A setting sent by radio arrives with the sensor's next report.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Over USB, type `show` to see the DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. To change a setting, send a downlink on port 1, such as `{"door_delay_min": 10}`. `{"link": "receiver"}` goes back to the home receiver.

LoRaWAN allows only a little sending each hour. On a busy gate some reports are therefore late, also a left-open warning, and several openings can come in one report. `count` still has them all. For a busy gate, the home receiver is the better choice.

## Battery

**Expected life without any sun: about seven months with 20 openings a day.** This is a calculation and not a measurement, from about 400 usable mAh:

| Use | mAh a day |
|---|---|
| The cell's own loss | 0.5 |
| Sleeping, and looking at the gate twice a second | 0.7 |
| 24 hourly reports | 0.25 |
| 20 openings, which make 40 reports | 0.4 |
| **Together** | **about 1.9** |

A gate that rattles without a pause would add about 3 mAh a day, which still leaves over two months. Sums like these tend to be hopeful, and heat and a weak radio link shorten the life. The panel gives up to 60 mA, so an hour of good sun should be far more than a day's use. Below 3.55 V the receiver says that the battery is low.

Solar charging stops while the battery is above 40 °C, which on a hot day can mean that it charges only in the morning and evening. To charge by hand, take the hood off and use the XIAO's USB-C socket, indoors. The heat switch does not act on USB charging.

> [!WARNING]
> - Do not use a swollen, dented, wet or unprotected cell.
> - In full summer sun, measure the temperature inside the case before you leave it there for good. Lithium cells usually must not get hotter than 60 °C.

## Limits

- **It knows shut or not shut.** It cannot tell how far the gate is open, or whether it is locked.
- **Very short openings.** It looks twice a second, so an opening of less than half a second can be missed. A gate that shakes in the wind adds to `count`.
- **No receiver, no message.** Messages need the receiver, its power and your internet. If the receiver was off, the sensor keeps trying, but it does not tell when each opening happened.
- **Rain.** The case sheds rain but is not sealed against standing water or a pressure washer.
- **Strength is only a calculation.** The post bracket was tested on a computer as an solid ASA print, at 60 °C, with a push of 100 N (about 10 kg) on the case. The goal was twice the strength it needs:

  | Post bracket | Pushed down | Pulled away from the post | Pushed sideways |
  |---|---|---|---|
  | On four screws | 9.7 | 2.4 | 3.1 |
  | On two bands round a pipe | 8.0 | 2.3 | 3.4 |

  A poor print could break at about two thirds of that pull. Its own weight for 10 years came out far above the goal. The flat bracket reached 2.1 to 3.0 on two screws in a flat surface, and must not hang on bands alone. The bands, the screws and what they are fixed to were not checked. Do not put it where it could fall on somebody.
- **Lightning.** A long cable or a tall metal post near a storm can destroy the electronics. The circuit board's surge chip is only for static and distant storms, and does not change this.
- **Magnets** from a gate contact are strong. Keep loose ones away from children and pacemakers.
- **Privacy.** A gate's times say when people are at home. Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them. Tell the people who live with it.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the gate sensor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 320 x 300 x 140 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

**Untested so far:** the print, the wiring, the radio range beside steel, how near the magnet has to be on steel with and without the pads, the battery life, rain, summer heat, and years of wind.

**What to improve**

- Measure the range with the bracket at several distances from a steel post, and choose the distance and the antenna from that. An antenna made for outdoors, above the post, would be better still.
- One circuit board with its own certified radio module, in place of the two bought radio boards, in a moulded case with a gasket, a vent and a cable gland, with tested protection against surges on the contact's cable.
- A cell for high temperatures, or lithium iron phosphate, and a charger with a temperature sensor.
- A sensor without a cable: a contact with its own radio, or a tilt or magnetic field sensor on the gate itself, if the antenna can be kept clear of the metal.
- Waking on the contact, in place of looking twice a second.
- A different key in each unit, set at the factory, and encryption on the home link too.
- Signs of tampering: the case opened or pulled off, or a second magnet held against it.
- Software updates by radio or Bluetooth, and a test jig for the production line.

**What to look at for approval** (a starting point, not legal advice, so ask a test laboratory)

| For | Look at |
|---|---|
| Radio in India | Equipment Type Approval (ETA) from the WPC wing |
| Battery in India | BIS registration, IS 16046, which follows IEC 62133 |
| Sending batteries | UN 38.3 |
| Rain and dust | IEC 60529 for the IP rating |
| Europe | CE marking under the Radio Equipment Directive, with EN 300 220 for this kind of radio |
| Use in an intrusion alarm | EN 50131-2-6 for magnetic opening contacts, and EN 50131-5-3 for wireless ones. This design does not claim to meet them |
| Use with a motor gate | EN 12453 for the safety of powered gates. This sensor is no part of such a safety system |

## In this repository

| Folder | What is in it |
|---|---|
| [`hardware/pcb`](hardware/pcb) | The circuit board, not made or tested yet. `board.py` is the short description that the KiCad files were made from. |
| [`firmware/gate_sensor`](firmware/gate_sensor) | The program. `contact_watch.h` watches the contact and is the same as in the door sensor. `report_pace.h` holds back a gate that rattles. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, and the source of the 3D model in `source` |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has the MIT license too.
