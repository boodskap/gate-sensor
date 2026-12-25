"""Gate sensor board for the shared solar case. x and y are the case's own (middle of the base = 0, 0)."""
from boardkit import Board, run
# The left end of the tray stays free for the plugs' wires and the contact's cable, which comes up there.
# The board lies on foam tape, and a foam pad between the LoRa board and the hood's roof holds it down (see the README)
b = Board("gate_sensor", "Gate sensor board", version="0.2",
          outline=[(-9.5, -20, 0.4), (34, -20, 4.5), (34, 20, 4.5), (-9.5, 20), (-9.5, 10), (-17, 10), (-17, -18.8), (-9.5, -18.8, 0.4)],
          notes=["Pins as in gate_sensor.ino: D7 gate contact to GND (closed = gate shut). D0 and D6 are free.",
                 "One contact: J4 pins 1 and 4. Two leaves: first contact on pins 1 and 2, second on 3 and 4. They are then in series."])
# The radio boards' pins keep clear of the tray's two steel screw heads at (31, 15.5) and (31, -15.5): don't move them outward
b.core(xiao=(20.3, 9.6), wio=(20.3, -9.0), rot=-90, d0=None, d6=None, d7="GATE")
b.battery(plug=(-5.2, 14.5), fet=(13.9, 10.4), res=(14.1, 6.8), plug_rot=90)
b.solar(panel=(-4.5, 2.0), switch=(5.0, 9.0), zener=(16.3, -6.4), schottky=(19.9, -6.4), panel_rot=90, switch_rot=90, zener_rot=90, schottky_rot=90)
B = "Gate contact, on a cable outside"
b.jst("J4", "XH", 4, "CONTACT", {1: "CONTACT", 2: "LEAVES", 3: "LEAVES", 4: "GND"}, (5.0, -13.0), 90, {1: "1", 2: "2", 3: "3", 4: "4"}, B)
# Right at the plug, before any resistor: takes static and the spikes that lightning nearby puts on the cable
b.add("U3", "Power_Protection:USBLC6-2SC6", "Package_TO_SOT_SMD:SOT-23-6", "USBLC6-2SC6", {1: "CONTACT", 2: "GND", 3: "LEAVES", 4: "LEAVES", 5: None, 6: "CONTACT"}, (-3.6, -12.5), 0, "USBLC6-2SC6", "Protection against static and surges for two wires, SOT-23-6", B)
b.res("R2", "1k", {1: "CONTACT", 2: "GATE"}, (24.2, -12.4), 90, block=B)
b.radio_caps(c10u=(28.1, -5.0), c100n=(24.2, -6.0), rot10=90)
run(b)
