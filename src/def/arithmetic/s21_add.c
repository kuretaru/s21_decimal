#include <stddef.h>

#include "../../s21_decimal.h"
#include "../helper/s21_unsigned_decimal_utils.h"

static int s21_add_positive(s21_decimal v1, s21_decimal v2, s21_decimal *res,
                            int sign);
static int s21_sub_positive(s21_decimal v1, s21_decimal v2, s21_decimal *res);

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  if (!result) return 1;
  s21_null_decimal(result);
  int result_code = 0;

  if (s21_is_mantissa_zero(value_1)) {
    *result = value_2;
  } else if (s21_is_mantissa_zero(value_2)) {
    *result = value_1;
  } else {
    int sign1 = s21_get_sign(value_1);
    int sign2 = s21_get_sign(value_2);

    if (sign1 == sign2) {
      result_code = s21_add_positive(value_1, value_2, result, sign1);
    } else {
      s21_decimal abs1 = value_1;
      s21_decimal abs2 = value_2;
      s21_set_sign(&abs1, 0);
      s21_set_sign(&abs2, 0);

      int cmp = s21_compare(abs1, abs2);
      int res_sign = 0;

      if (cmp >= 0) {
        result_code = s21_sub_positive(abs1, abs2, result);
        res_sign = sign1;
      } else {
        result_code = s21_sub_positive(abs2, abs1, result);
        res_sign = sign2;
      }
      s21_set_sign(result, res_sign);
      if (result_code != 0) s21_null_decimal(result);
    }
    s21_trim_trailing_zeros(result);
  }
  if (s21_is_mantissa_zero(*result)) s21_set_sign(result, 0);
  return result_code;
}

static int s21_add_positive(s21_decimal v1, s21_decimal v2, s21_decimal *res,
                            int sign) {
  if (s21_normalize_scales(&v1, &v2) != 0) {
    return sign ? 2 : 1; /* Overflow */
  }

  int scale = s21_get_scale(v1);
  s21_unsigned_decimal u1, u2, ures;
  s21_unsigned_null_decimal(&ures);

  s21_unsigned_copy_from_decimal(v1, &u1);
  s21_unsigned_copy_from_decimal(v2, &u2);

  if (s21_unsigned_add(u1, u2, &ures)) {
    if (scale == 0) return sign ? 2 : 1; /* Overflow */

    s21_bankers_round_and_divide_by_10(&v1);
    s21_bankers_round_and_divide_by_10(&v2);
    return s21_add_positive(v1, v2, res, sign);
  }

  if (!s21_unsigned_fits_in_decimal(ures)) {
    if (scale == 0) return sign ? 2 : 1;

    s21_bankers_round_and_divide_by_10(&v1);
    s21_bankers_round_and_divide_by_10(&v2);
    return s21_add_positive(v1, v2, res, sign);
  }

  s21_unsigned_copy_to_decimal(ures, res);
  s21_set_scale(res, scale);
  s21_set_sign(res, sign);
  return 0;
}

static int s21_sub_positive(s21_decimal v1, s21_decimal v2, s21_decimal *res) {
  if (s21_normalize_scales(&v1, &v2) != 0) {
    return 1;
  }

  int scale = s21_get_scale(v1);
  s21_unsigned_decimal u1, u2, ures;
  s21_unsigned_null_decimal(&ures);

  s21_unsigned_copy_from_decimal(v1, &u1);
  s21_unsigned_copy_from_decimal(v2, &u2);

  if (s21_unsigned_subtract(&u1, u2)) {
    return 2;
  }

  s21_unsigned_copy_to_decimal(u1, res);
  s21_set_scale(res, scale);
  return 0;
}

int s21_normalize_scales(s21_decimal *v1, s21_decimal *v2) {
  int scale1 = s21_get_scale(*v1);
  int scale2 = s21_get_scale(*v2);

  while (scale1 != scale2) {
    if (scale1 < scale2) {
      if (s21_helper_multiply_mantissa_by_10(v1) != 0) {
        if (s21_bankers_round_and_divide_by_10(v2) != 0) {
          return 1;
        }
        scale2--;
      } else {
        scale1++;
      }
    } else {
      if (s21_helper_multiply_mantissa_by_10(v2) != 0) {
        if (s21_bankers_round_and_divide_by_10(v1) != 0) {
          return 1;
        }
        scale1--;
      } else {
        scale2++;
      }
    }
  }
  s21_set_scale(v1, scale1);
  s21_set_scale(v2, scale2);

  return 0;
}
