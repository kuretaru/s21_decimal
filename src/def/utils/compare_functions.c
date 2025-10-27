#include "../../s21_decimal.h"

compare_result_t s21_compare_magnitude(s21_decimal a, s21_decimal b) {
  compare_result_t result = COMPARE_EQUAL;
  for (int i = 2; i >= 0 && result == COMPARE_EQUAL; --i) {
    if (a.bits[i] > b.bits[i]) result = COMPARE_GREATER;
    if (a.bits[i] < b.bits[i]) result = COMPARE_LESS;
  }
  return result;
}

compare_result_t s21_compare(s21_decimal a, s21_decimal b) {
  int sign_a = s21_get_sign(a);
  int sign_b = s21_get_sign(b);

  compare_result_t result;

  if (sign_a != sign_b) {
    result = sign_a ? COMPARE_LESS : COMPARE_GREATER;
  } else {
    s21_decimal a_aligned = a;
    s21_decimal b_aligned = b;
    s21_normalize(&a_aligned, &b_aligned);

    result = s21_compare_magnitude(a_aligned, b_aligned);

    if (sign_a) {
      if (result == COMPARE_GREATER)
        result = COMPARE_LESS;
      else if (result == COMPARE_LESS)
        result = COMPARE_GREATER;
    }
  }
  return result;
}

void s21_normalize(s21_decimal *a, s21_decimal *b) {
  int scale_a = s21_get_scale(*a);
  int scale_b = s21_get_scale(*b);

  while (scale_a < scale_b) {
    if (!mul_by_10(a)) {
      ++scale_a;
    } else {
      div_by_10(b);
      --scale_b;
    }
  }
  while (scale_b < scale_a) {
    if (!mul_by_10(b)) {
      ++scale_b;
    } else {
      div_by_10(a);
      --scale_a;
    }
  }

  s21_set_scale(a, scale_a);
  s21_set_scale(b, scale_b);
}

int mul_by_10(s21_decimal *value) {
  uint64_t carry = 0;
  for (int i = 0; i < 3; ++i) {
    uint64_t prod = (uint64_t)value->bits[i] * 10 + carry;
    value->bits[i] = (uint32_t)(prod & 0xFFFFFFFF);
    carry = prod >> 32;
  }
  return carry ? 1 : 0; /* true - There was an overflow */
}