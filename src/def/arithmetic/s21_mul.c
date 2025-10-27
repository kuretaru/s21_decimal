#include <stddef.h>
#include <string.h>

#include "../../s21_decimal.h"
#include "../helper/s21_unsigned_decimal_utils.h"

// Forward declarations for static helpers if not globally available
static int handle_special_mul_cases(s21_decimal v1, s21_decimal v2,
                                    s21_decimal *res);
static int normalize_mul_product(s21_unsigned_decimal *product, int *scale,
                                 int sign);
static void apply_bankers_rounding(s21_unsigned_decimal *product,
                                   int remainder);
static int finalize_mul_result(s21_unsigned_decimal product, int scale,
                               int sign, s21_decimal *res);

#define S21_MAX_DECIMAL_SCALE 28

static void s21_decimal_to_unsigned(s21_decimal src,
                                    s21_unsigned_decimal *dst) {
  memset(dst->bits, 0, sizeof(dst->bits));
  memcpy(dst->bits, src.bits, sizeof(unsigned int) * 3);
}

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  if (result == NULL) return 1;
  s21_null_decimal(result);

  int pre_check = handle_special_mul_cases(value_1, value_2, result);
  if (pre_check != -1) return pre_check;

  int res_sign = s21_get_sign(value_1) ^ s21_get_sign(value_2);
  int res_scale = s21_get_scale(value_1) + s21_get_scale(value_2);

  s21_unsigned_decimal u_value_1, u_value_2;
  s21_decimal_to_unsigned(value_1, &u_value_1);
  s21_decimal_to_unsigned(value_2, &u_value_2);

  s21_unsigned_decimal product;
  s21_unsigned_multiply_mantissas(&u_value_1, &u_value_2, &product);

  int normalize_status = normalize_mul_product(&product, &res_scale, res_sign);
  if (normalize_status != 0) return normalize_status;

  return finalize_mul_result(product, res_scale, res_sign, result);
}

static int handle_special_mul_cases(s21_decimal v1, s21_decimal v2,
                                    s21_decimal *res) {
  if (s21_is_mantissa_zero(v1) || s21_is_mantissa_zero(v2)) {
    s21_null_decimal(res);
    return 0;
  }
  return -1;
}

static int normalize_mul_product(s21_unsigned_decimal *product, int *scale,
                                 int sign) {
  int remainder = 0;
  while (!s21_unsigned_fits_in_decimal(*product) ||
         *scale > S21_MAX_DECIMAL_SCALE) {
    if (*scale == 0 && !s21_unsigned_fits_in_decimal(*product)) {
      return sign ? 2 : 1;
    }
    s21_unsigned_divide_by_10(product, &remainder);
    (*scale)--;
  }
  apply_bankers_rounding(product, remainder);
  return 0;
}

/**
 * @brief Applies banker's rounding to the 192-bit product.
 */
static void apply_bankers_rounding(s21_unsigned_decimal *product,
                                   int remainder) {
  // ИСПРАВЛЕНИЕ: Логика банковского округления теперь использует
  // s21_unsigned_add
  if (remainder > 5 || (remainder == 5 && (product->bits[0] & 1))) {
    s21_unsigned_decimal one;
    s21_unsigned_null_decimal(&one);
    one.bits[0] = 1;
    // Вызываем нашу новую функцию. Третий аргумент - указатель.
    s21_unsigned_add(*product, one, product);
  }
}

static int finalize_mul_result(s21_unsigned_decimal product, int scale,
                               int sign, s21_decimal *res) {
  if (scale < 0) return sign ? 2 : 1;

  if (!s21_unsigned_fits_in_decimal(product)) {
    if (scale > 0) {
      int remainder;
      s21_unsigned_divide_by_10(&product, &remainder);
      scale--;
      if (!s21_unsigned_fits_in_decimal(product)) return sign ? 2 : 1;
    } else {
      return sign ? 2 : 1;
    }
  }

  s21_unsigned_copy_to_decimal(product, res);
  s21_set_scale(res, scale);
  s21_set_sign(res, sign);

  if (s21_is_mantissa_zero(*res)) s21_set_sign(res, 0);

  return 0;
}
