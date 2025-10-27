#include "test.h"

int main(void) {
  int number_failed = 0;

  Suite *truncate = truncate_suite();
  Suite *round = round_suite();
  Suite *floor = floor_suite();
  Suite *negate = negate_suite();
  Suite *compare = compare_suite();
  Suite *converters = s21_decimal_converters_suite();
  Suite *add = s21_add_suite();
  Suite *sub = s21_sub_suite();
  Suite *mul = s21_mul_suite();
  Suite *div = s21_div_suite();

  SRunner *sr = srunner_create(truncate);
  srunner_add_suite(sr, round);
  srunner_add_suite(sr, floor);
  srunner_add_suite(sr, negate);
  srunner_add_suite(sr, compare);
  srunner_add_suite(sr, converters);
  srunner_add_suite(sr, add);
  srunner_add_suite(sr, sub);
  srunner_add_suite(sr, mul);
  srunner_add_suite(sr, div);

  srunner_run_all(sr, CK_NORMAL);
  number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);

  return (number_failed == 0) ? 0 : 1;
}
