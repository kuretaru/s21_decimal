#include <limits.h>  // INT_MIN, INT_MAX
#include <stddef.h>

#include "../../s21_decimal.h"  // s21_null_decimal, s21_set_sign

/**
 * @brief Converts an integer to an s21_decimal.
 *
 * @param src The source integer value.
 * @param dst Pointer to the destination s21_decimal structure.
 * @return 0 on success (OK).
 * @return 1 on conversion error (e.g., dst is NULL).
 */
int s21_from_int_to_decimal(int src, s21_decimal *dst) {
  int return_code = 1;  // Assume error by default

  if (dst != NULL) {
    s21_null_decimal(dst);  // Initialize all bits to 0

    if (src < 0) {
      s21_set_sign(dst, 1);
      if (src == INT_MIN) {
        // Magnitude of INT_MIN is (unsigned int)INT_MAX + 1U
        dst->bits[0] = (unsigned int)INT_MAX + 1U;
      } else {
        dst->bits[0] = (unsigned int)(-src);
      }
    } else {
      // s21_set_sign(dst, 0); // Sign is already 0 after s21_null_decimal
      dst->bits[0] = (unsigned int)src;
    }
    // Scale is implicitly 0 after s21_null_decimal
    return_code = 0;  // OK
  }
  return return_code;
}