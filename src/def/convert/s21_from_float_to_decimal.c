#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../s21_decimal.h"

// s21_null_decimal, s21_set_sign, s21_set_scale,
// s21_helper_multiply_mantissa_by_10 in s21_decimal_utils.

static const float S21_MAX_FLOAT_TO_CONVERT = 7.922816e+28f;
static const float S21_MIN_FLOAT_ABS_TO_CONVERT = 1e-28f;
static const int S21_MAX_DECIMAL_SCALE = 28;
static const int S21_FLOAT_SIG_DIGITS_FOR_SPRINTF = 6;  // For "%.6e" format

typedef struct {
  unsigned long long mantissa_ll;
  int exponent_val;
  int fractional_digits_in_coeff;
  int sign_val;   // Renamed to avoid conflict with function parameter
} float_parts_t;  // Typedef'd struct

/**
 * @brief Handles special float cases: NaN, Inf, 0, out of bounds.
 * @param src Input float.
 * @param dst Destination decimal (initialized to 0 with sign if error).
 * @param parts Pointer to float_parts_t to store sign.
 * @return 0 if normal processing should continue.
 * @return 1 if an error occurred or special case handled (e.g. 0.0f).
 *         If 1, dst is set appropriately (0.0 or 0.0 with sign).
 */
static int s21_float_handle_special_cases(float src, s21_decimal *dst,
                                          float_parts_t *parts) {
  int result_status = 0;  // 0 = continue, 1 = handled/error
  // dst is already null_decimal'd by caller before this
  if (isnan(src) || isinf(src)) {
    result_status = 1;
  } else {
    parts->sign_val = signbit(src);
    float abs_src = fabsf(src);

    if (abs_src == 0.0f) {
      s21_set_sign(dst, parts->sign_val);
      result_status = 1;  // Handled: 0.0f
    } else if (abs_src < S21_MIN_FLOAT_ABS_TO_CONVERT) {
      s21_set_sign(dst, parts->sign_val);  // dst is 0.0 with sign
      result_status = 1;                   // Error: too small
    } else if (abs_src > S21_MAX_FLOAT_TO_CONVERT) {
      result_status = 1;  // Error: too large
    }
  }
  return result_status;
}

/**
 * @brief Parses float string (from sprintf) into its components.
 * @param abs_src Absolute value of the source float.
 * @param parts Pointer to float_parts_t to store parsed values.
 * @return 0 on success, 1 on parsing error.
 */
static int s21_float_parse_string_parts(float abs_src, float_parts_t *parts) {
  int parse_status = 1;  // Assume error
  char buffer[64];
  sprintf(buffer, "%.*e", S21_FLOAT_SIG_DIGITS_FOR_SPRINTF, (double)abs_src);

  char *e_ptr = strchr(buffer, 'e');
  if (e_ptr != NULL) {
    parts->exponent_val = atoi(e_ptr + 1);
    *e_ptr = '\0';  // Isolate coefficient string

    char *dot_ptr = strchr(buffer, '.');
    if (dot_ptr != NULL) {
      parts->fractional_digits_in_coeff = strlen(dot_ptr + 1);
      memmove(dot_ptr, dot_ptr + 1, parts->fractional_digits_in_coeff + 1);
    } else {
      parts->fractional_digits_in_coeff = 0;
    }
    parts->mantissa_ll = strtoull(buffer, NULL, 10);
    parse_status = 0;  // Success
  }
  return parse_status;
}

/**
 * @brief Adjusts decimal scale if it's negative (number is large).
 * @param dst The s21_decimal to adjust.
 * @param decimal_scale Pointer to the scale value (will be set to 0).
 * @return 0 on success, 1 on overflow during mantissa multiplication.
 */
static int s21_float_adjust_scale_large(s21_decimal *dst, int *decimal_scale) {
  int adjust_status = 0;  // OK
  int num_tens_to_multiply = -(*decimal_scale);
  *decimal_scale = 0;  // Target scale

  for (int i = 0; i < num_tens_to_multiply && adjust_status == 0; ++i) {
    if (s21_helper_multiply_mantissa_by_10(dst) != 0) {
      adjust_status = 1;  // Overflow
    }
  }
  return adjust_status;
}

/**
 * @brief Adjusts decimal scale if it's > MAX_SCALE (number is small).
 *        Rounds the mantissa if necessary.
 * @param dst The s21_decimal to adjust (assumes mantissa in bits[0]).
 * @param decimal_scale Pointer to the scale value (will be set to MAX_SCALE or
 * less).
 */
static void s21_float_adjust_scale_small(s21_decimal *dst, int *decimal_scale) {
  int diff = *decimal_scale - S21_MAX_DECIMAL_SCALE;
  unsigned int current_mantissa = dst->bits[0];

  for (int i = 0; i < diff; ++i) {
    if (current_mantissa == 0) break;
    unsigned int remainder = current_mantissa % 10;
    current_mantissa /= 10;
    if (i == diff - 1 && remainder >= 5) {  // Round on last division
      current_mantissa++;
    }
  }
  dst->bits[0] = current_mantissa;
  *decimal_scale = S21_MAX_DECIMAL_SCALE;
  // If mantissa became 0, scale should reflect that later
}

/**
 * @brief Converts a float to an s21_decimal.
 * Handles NaN, Infinity, and out-of-range values.
 * Rounds to 7 significant digits if more are present in the float.
 *
 * @param src The source float value.
 * @param dst Pointer to the destination s21_decimal structure.
 * @return 0 on success (OK).
 * @return 1 on conversion error.
 */
int s21_from_float_to_decimal(float src, s21_decimal *dst) {
  int return_code = 1;  // Assume error

  if (dst != NULL) {
    s21_null_decimal(dst);
    float_parts_t parts = {0};

    if (s21_float_handle_special_cases(src, dst, &parts) == 0) {
      // Normal processing, src is not NaN/Inf/0/Out_of_bounds
      if (s21_float_parse_string_parts(fabsf(src), &parts) == 0) {
        if (parts.mantissa_ll == 0) {         // Coefficient rounded to 0
          s21_set_sign(dst, parts.sign_val);  // dst is 0.0 with sign
          return_code = 0;                    // OK
        } else {
          dst->bits[0] = (unsigned int)parts.mantissa_ll;
          int current_scale =
              parts.fractional_digits_in_coeff - parts.exponent_val;
          int scale_adjust_error = 0;

          if (current_scale < 0) {
            if (s21_float_adjust_scale_large(dst, &current_scale) !=
                0) {  // !!! 6-level !!!
              scale_adjust_error = 1;
            }
          } else if (current_scale > S21_MAX_DECIMAL_SCALE) {
            s21_float_adjust_scale_small(dst, &current_scale);
          }
          // Final check on scale validity after adjustments
          if (scale_adjust_error == 0 && current_scale >= 0 &&
              current_scale <= S21_MAX_DECIMAL_SCALE) {
            if (dst->bits[0] == 0 && dst->bits[1] == 0 && dst->bits[2] == 0) {
              current_scale = 0;  // Normalize zero
            }
            s21_set_scale(dst, current_scale);
            s21_set_sign(dst, parts.sign_val);
            return_code = 0;  // OK
          }  // Else: scale adjustment error or invalid scale, return_code
             // remains 1
        }
      }  // Else: string parsing error, return_code remains 1 (dst is 0.0 with
         // sign if error occurred in parse)
    } else {  // Special case was handled or error occurred
      // If dst was set (e.g. for 0.0f, or 0.0f with sign for too small/large)
      // check if it's an error or successful handling of 0.0f
      if (fabsf(src) == 0.0f && !isnan(src) && !isinf(src)) {
        return_code = 0;  // Successfully handled 0.0f
      }  // Else it was an error (NaN, Inf, too small/large), return_code
         // remains 1
    }
  }  // Else: dst is NULL, return_code remains 1

  return return_code;
}