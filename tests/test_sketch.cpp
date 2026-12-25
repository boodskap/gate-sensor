// Runs the sketch itself against a pretend gate. Runs on a computer: tests/run.sh
#include <cstdio>

#include "gate_sensor.ino"

uint32_t fakeMs = 0;
bool fakePullUp = false;
uint16_t fakeBatteryMv = 4000;
int32_t fakeDoorDelayMin = -1;
static bool shut = true;
static int chatter = 0;  // readings that still flip
bool fakeMagnetNear() {
  if (chatter > 0) return chatter-- % 2 ? shut : !shut;
  return shut;
}

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

static bool receiverThere = true;
static int early = 0;
static sensorlink::Report last;
static void round() {
  last = sensorlink::Report();
  measure(last, 25);
  delay(400);  // the radio
  reported(receiverThere);
}
// Sleeps as sensor_node.h does, and sends an early report at once.
static void sleepMs(uint32_t ms) {
  const uint32_t start = millis();
  while (millis() - start < ms) {
    if (reportNow()) {
      early++;
      round();
    }
    CHECK(!fakePullUp);  // never left on: it would drain the battery
    delay(SLEEP_STEP_MS);
  }
}
static bool says(bool open, bool leftOpen, int count) {
  return last.values.count == 3 && last.values.get(sensorlink::kOpen, -1) == open && last.values.get(sensorlink::kLeftOpen, -1) == leftOpen &&
         last.values.get(sensorlink::kCount, -1) == count && last.values.list[0].code == sensorlink::kOpen;
}

int main() {
  setup();
  round();
  CHECK(says(false, false, 0));
  sleepMs(3600000);
  CHECK(early == 0);

  // Opened and shut
  shut = false;
  sleepMs(2000);
  CHECK(early == 1 && says(true, false, 1));
  sleepMs(60000);
  shut = true;
  sleepMs(2000);
  CHECK(early == 2 && says(false, false, 1));

  // A contact that chatters makes one opening of it
  shut = false;
  chatter = 5;
  sleepMs(3000);
  CHECK(early == 3 && says(true, false, 2));

  // Left open: warned once after five minutes, not before
  sleepMs(4 * 60000);
  CHECK(early == 3);
  sleepMs(70000);
  CHECK(early == 4 && says(true, true, 2));
  sleepMs(3600000);
  CHECK(early == 4);
  shut = true;
  sleepMs(2000);
  CHECK(early == 5 && says(false, false, 2));

  // Opened and shut again while the receiver was off: the count tells it afterwards
  receiverThere = false;
  shut = false;
  sleepMs(3000);
  shut = true;
  sleepMs(3000);
  receiverThere = true;
  sleepMs(1000);
  CHECK(says(false, false, 3));
  early = 0;
  sleepMs(60000);
  CHECK(early == 0);

  // 0 minutes: never warn
  fakeDoorDelayMin = 0;
  shut = false;
  sleepMs(3 * 3600000);
  CHECK(early == 1 && says(true, false, 4));
  // Switched on later, it counts the time that has passed already
  fakeDoorDelayMin = 120;
  sleepMs(1000);
  CHECK(early == 2 && says(true, true, 4));
  shut = true;
  sleepMs(2000);

  // The board's clock goes back to 0 at 4194303999 ms. A gate that was just opened is not left open.
  fakeDoorDelayMin = 5;
  early = 0;
  fakeMs = 4194303000u;
  sleepMs(500);
  shut = false;
  sleepMs(500);
  fakeMs = 0;
  sleepMs(2 * 60000);
  CHECK(early == 1 && says(true, false, 5));
  sleepMs(4 * 60000);
  CHECK(early == 2 && says(true, true, 5));

  // An empty battery sends nothing
  fakeBatteryMv = 3200;
  shut = true;
  sleepMs(5000);
  CHECK(early == 2);
  fakeBatteryMv = 4000;
  sleepMs(1000);
  CHECK(early == 3 && says(false, false, 5));

  // A gate that rattles all night: a few reports at once, then one every five minutes. The count
  // has every opening, and once the wind drops the latest state arrives.
  sleepMs(3600000);
  early = 0;
  for (int i = 0; i < 8 * 3600 / 20; i++) {
    shut = false;
    sleepMs(10000);
    shut = true;
    sleepMs(10000);
  }
  std::printf("Rattling for 8 hours: %d reports for %d openings\n", early, 8 * 3600 / 20);
  CHECK(early >= 100 && early <= 12 + 8 * 12 + 1);
  sleepMs(6 * 60000);
  CHECK(says(false, false, 5 + 1440));
  early = 0;
  sleepMs(3600000);
  CHECK(early == 0);

  // Left open just after it rattled: the warning does not wait
  for (int i = 0; i < 100; i++) {
    shut = !shut;
    sleepMs(3000);
  }
  shut = false;
  sleepMs(5 * 60000 + 5000);
  CHECK(says(true, true, 5 + 1440 + 51));
  shut = true;
  sleepMs(6 * 60000);
  CHECK(says(false, false, 5 + 1440 + 51));

  // Two leaves: the contacts are in series, so either leaf opens the loop. To the sensor that
  // looks the same as one contact.

  // Switched on with the gate open: no opening is counted
  ContactWatch other(D7);
  shut = false;
  other.look(300000);
  CHECK(other.isOpen() && other.opens() == 0 && other.news());

  std::printf(failures ? "%d checks failed\n" : "All gate sensor checks passed\n", failures);
  return failures != 0;
}
