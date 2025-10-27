#include "../../s21_decimal.h"

int div_by_10(s21_decimal *value) {
  uint64_t rem = 0;
  for (int i = 2; i >= 0; --i) {
    rem = (rem << 32) | value->bits[i];
    value->bits[i] = (uint32_t)(rem / 10);
    rem = rem % 10;
  }
  return (int)rem;
}

int my_truncate(s21_decimal *value) {
  int mod = 0;
  int scale = (value->bits[3] >> 16) & 0xFF;
  for (int i = 0; i < scale; i++) {
    mod = div_by_10(value);
  }
  value->bits[3] &= ~(0xFF << 16);
  return mod;
}

int increment_decimal(s21_decimal *value) {
  unsigned carry = 1;
  for (int i = 0; i < 3 && carry != 0; ++i) {
    unsigned long long sum = (unsigned long long)value->bits[i] + carry;
    value->bits[i] = (unsigned)sum;
    carry = sum >> 32;
  }
  return carry;
}

int check_correct_value(s21_decimal *value) {
  return (s21_get_scale(*value) <= 28 && !(value->bits[3] & (0x7F00FFFF)));
}
