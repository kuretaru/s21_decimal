#ifndef S21_UNSIGNED_DECIMAL_UTILS_H
#define S21_UNSIGNED_DECIMAL_UTILS_H

#include "../../s21_decimal.h"

void s21_unsigned_null_decimal(s21_unsigned_decimal *dst);

void s21_unsigned_copy_from_decimal(s21_decimal src, s21_unsigned_decimal *dst);
void s21_unsigned_copy_to_decimal(s21_unsigned_decimal src, s21_decimal *dst);

int s21_unsigned_add(s21_unsigned_decimal value_1, s21_unsigned_decimal value_2,
                     s21_unsigned_decimal *result);

int s21_unsigned_multiply_by_10(s21_unsigned_decimal *value);
int s21_unsigned_divide_by_10(s21_unsigned_decimal *value, int *last_digit);

int s21_unsigned_multiply_mantissas(s21_unsigned_decimal *value_1,
                                    s21_unsigned_decimal *value_2,
                                    s21_unsigned_decimal *product);

int s21_unsigned_long_division(s21_unsigned_decimal dividend,
                               s21_unsigned_decimal divisor,
                               s21_unsigned_decimal *quotient,
                               s21_unsigned_decimal *remainder);

int s21_unsigned_is_zero(s21_unsigned_decimal value);
int s21_unsigned_fits_in_decimal(s21_unsigned_decimal value);
int s21_unsigned_subtract(s21_unsigned_decimal *a, s21_unsigned_decimal b);

#endif  // S21_UNSIGNED_DECIMAL_UTILS_H