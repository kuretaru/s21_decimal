#include "../../s21_decimal.h"

/**
 * @brief Subtracts one s21_decimal value from another (value_1 - value_2).
 *
 * This function calculates the difference between `value_1` and `value_2`.
 * It leverages the `s21_add` function by computing `value_1 + (-value_2)`.
 *
 * @param value_1 The s21_decimal minuend.
 * @param value_2 The s21_decimal subtrahend.
 * @param result Pointer to an s21_decimal structure where the difference will
 * be stored.
 * @return int Return code (inherited from s21_add):
 *         - 0: OK (subtraction successful).
 *         - 1: Value is too large or equal to positive infinity (overflow).
 *         - 2: Value is too small or equal to negative infinity
 * (underflow/overflow). (Error code 3 for division by zero is not applicable)
 */
int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  if (result == NULL) {
    // According to s21_add's error codes, 1 could mean overflow or NULL.
    // Let's be consistent.
    return 1;  // Error: NULL result pointer
  }
  s21_null_decimal(result);  // Initialize result

  // --- Strategy: value_1 - value_2  ===  value_1 + (-value_2) ---

  s21_decimal negated_value_2;
  int negate_status = s21_negate(value_2, &negated_value_2);

  if (negate_status != 0) {
    // This shouldn't happen if s21_negate is robust and only fails on NULL
    // result, which we are not passing here. But for completeness:
    return 1;  // Indicate an internal error during negation
  }

  // Now, delegate to the addition function.
  // The error codes from s21_add (0, 1, 2) are directly applicable.
  return s21_add(value_1, negated_value_2, result);
}