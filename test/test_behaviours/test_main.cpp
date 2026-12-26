// Decision-logic tests. They run on the PC: pio test -e native
#include <LineFollower.h>
#include <ObstacleAvoider.h>
#include <RemoteControl.h>
#include <unity.h>

void setUp() {}
void tearDown() {}

static void expectSpeeds(int left, int right, const WheelSpeeds& actual) {
  TEST_ASSERT_EQUAL_INT_MESSAGE(left, actual.left, "left wheel");
  TEST_ASSERT_EQUAL_INT_MESSAGE(right, actual.right, "right wheel");
}

static void test_line_follower_steers_towards_the_line() {
  const LineFollower follower(65);
  expectSpeeds(65, 65, follower.decide(true, true));
  expectSpeeds(65, 0, follower.decide(false, true));  // right turn
  expectSpeeds(0, 65, follower.decide(true, false));  // left turn
  expectSpeeds(0, 0, follower.decide(false, false));
}

static const ObstacleAvoider::Config kConfig = {20, 200, 400, 400, 125, {100, -90}};

static void test_avoider_cruises_when_clear() {
  ObstacleAvoider avoider(kConfig);
  expectSpeeds(125, 125, avoider.update(0, 21));
  expectSpeeds(125, 125, avoider.update(10, UINT16_MAX));  // no echo
  TEST_ASSERT_TRUE(avoider.isCruising());
}

static void test_avoider_runs_full_manoeuvre() {
  ObstacleAvoider avoider(kConfig);
  expectSpeeds(0, 0, avoider.update(1000, 20));  // threshold is inclusive
  expectSpeeds(0, 0, avoider.update(1199, 20));
  expectSpeeds(-125, -125, avoider.update(1200, 20));
  expectSpeeds(-125, -125, avoider.update(1599, 200));
  expectSpeeds(100, -90, avoider.update(1600, 200));
  expectSpeeds(100, -90, avoider.update(1999, 200));
  expectSpeeds(125, 125, avoider.update(2000, 200));
}

static void test_avoider_survives_millis_rollover() {
  ObstacleAvoider avoider(kConfig);
  avoider.update(UINT32_MAX - 99, 5);  // 100 ms before the wrap
  expectSpeeds(0, 0, avoider.update(99, 5));
  expectSpeeds(-125, -125, avoider.update(100, 5));
}

static void test_remote_maps_commands() {
  RemoteControl remote(170);
  expectSpeeds(0, 0, remote.speeds());
  TEST_ASSERT_TRUE(remote.handle('F'));
  expectSpeeds(170, 170, remote.speeds());
  TEST_ASSERT_TRUE(remote.handle('B'));
  expectSpeeds(-170, -170, remote.speeds());
  TEST_ASSERT_TRUE(remote.handle('L'));
  expectSpeeds(-170, 170, remote.speeds());
  TEST_ASSERT_TRUE(remote.handle('R'));
  expectSpeeds(170, -170, remote.speeds());
  TEST_ASSERT_TRUE(remote.handle('S'));
  expectSpeeds(0, 0, remote.speeds());
}

static void test_remote_ignores_unknown_bytes() {
  RemoteControl remote(170);
  remote.handle('F');
  TEST_ASSERT_FALSE(remote.handle('\n'));
  TEST_ASSERT_FALSE(remote.handle('x'));
  expectSpeeds(170, 170, remote.speeds());
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_line_follower_steers_towards_the_line);
  RUN_TEST(test_avoider_cruises_when_clear);
  RUN_TEST(test_avoider_runs_full_manoeuvre);
  RUN_TEST(test_avoider_survives_millis_rollover);
  RUN_TEST(test_remote_maps_commands);
  RUN_TEST(test_remote_ignores_unknown_bytes);
  return UNITY_END();
}
