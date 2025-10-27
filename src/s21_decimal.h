#ifndef S21_DECIMAL_H
#define S21_DECIMAL_H
#include <stddef.h>
#include <stdint.h>

#define S21_RETURN_FALSE 0
#define S21_RETURN_TRUE 1

/**
 * @brief Enumeration for comparison results.
 */
typedef enum {
  COMPARE_LESS = -1,
  COMPARE_EQUAL = 0,
  COMPARE_GREATER = 1
} compare_result_t;

typedef struct {
  unsigned int bits[4];
} s21_decimal;
typedef struct {
  unsigned int bits[8];
} s21_unsigned_decimal;

// Macroses for the bit of sign and scale working
#define S21_SIGN_BIT_MASK 0x80000000U
#define S21_SCALE_SHIFT 16
#define S21_SCALE_MASK 0x00FF0000U
#define S21_UNUSED_BITS_MASK 0x7F00FFFFU

/**
 * @brief Initializes an s21_decimal structure to zero.
 * @param dst Pointer to the s21_decimal structure.
 */
void s21_null_decimal(s21_decimal *dst);

/**
 * @brief Gets the sign of an s21_decimal.
 * @param value The s21_decimal value.
 * @return 0 if positive or zero, 1 if negative.
 */
int s21_get_sign(s21_decimal value);

/**
 * @brief Sets the sign of an s21_decimal.
 * @param dst Pointer to the s21_decimal structure.
 * @param sign The desired sign (0 for positive, 1 for negative).
 */
void s21_set_sign(s21_decimal *dst, int sign);

/**
 * @brief Gets the scale (exponent) of an s21_decimal.
 * @param value The s21_decimal value.
 * @return The scale value (0-28).
 */
int s21_get_scale(s21_decimal value);

/**
 * @brief Sets the scale (exponent) of an s21_decimal.
 *        Ensures unused bits in bits[3] remain zero.
 * @param dst Pointer to the s21_decimal structure.
 * @param scale The desired scale value (0-28). Behavior for invalid scale is
 * undefined.
 */
void s21_set_scale(s21_decimal *dst, int scale);

// Helper functions
int s21_helper_multiply_mantissa_by_10(s21_decimal *val);
int s21_add_mantissas_only(s21_decimal value_1_mantissa,
                           s21_decimal value_2_mantissa,
                           s21_decimal *result_mantissa);
int s21_helper_divide_mantissa_by_10(s21_decimal *value, int *remainder_output);
int s21_is_mantissa_zero(s21_decimal val);
int s21_normalize_scales(s21_decimal *v1, s21_decimal *v2);
int s21_bankers_round_and_divide_by_10(s21_decimal *value);
int s21_trim_trailing_zeros(s21_decimal *value);

// lichaclo
int s21_negate(s21_decimal value, s21_decimal *result);
int s21_truncate(s21_decimal value, s21_decimal *result);
int s21_round(s21_decimal value, s21_decimal *result);
int s21_floor(s21_decimal value, s21_decimal *result);
int div_by_10(s21_decimal *value);
int mul_by_10(s21_decimal *value);
int my_truncate(s21_decimal *value);
int increment_decimal(s21_decimal *value);
int check_correct_value(s21_decimal *value);

int s21_is_less(s21_decimal, s21_decimal);
int s21_is_less_or_equal(s21_decimal, s21_decimal);
int s21_is_greater(s21_decimal, s21_decimal);
int s21_is_greater_or_equal(s21_decimal, s21_decimal);
int s21_is_equal(s21_decimal, s21_decimal);
int s21_is_not_equal(s21_decimal, s21_decimal);
compare_result_t s21_compare_magnitude(s21_decimal a, s21_decimal b);
compare_result_t s21_compare(s21_decimal a, s21_decimal b);
void s21_normalize(s21_decimal *a, s21_decimal *b);

// shanaecl
int s21_from_int_to_decimal(int src, s21_decimal *dst);
int s21_from_float_to_decimal(float src, s21_decimal *dst);
int s21_from_decimal_to_int(s21_decimal src, int *dst);
int s21_from_decimal_to_float(s21_decimal src, float *dst);

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);

#endif  // S21_DECIMAL_H