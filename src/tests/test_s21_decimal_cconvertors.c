#include <check.h>
#include <float.h>  // Для FLT_MAX, FLT_MIN, DBL_EPSILON (хотя для float лучше свой эпсилон)
#include <limits.h>
// #include <stdio.h>  // Для printf в отладочных целях (удалить в финальной версии!)
#include <stdlib.h>

#include "../s21_decimal.h"  // Путь к вашему главному заголовочному файлу

// Макрос для сравнения s21_decimal
// void s21_print_decimal(s21_decimal d) {
//   printf("bits[0]: %u\n", (unsigned int)d.bits[0]);
//   printf("bits[1]: %u\n", (unsigned int)d.bits[1]);
//   printf("bits[2]: %u\n", (unsigned int)d.bits[2]);
//   printf("bits[3]: 0x%08X (Sign: %d, Scale: %d)\n", (unsigned int)d.bits[3],
//          s21_get_sign(d), s21_get_scale(d));
// }

// --- Тесты для s21_from_int_to_decimal ---
START_TEST(test_from_int_to_decimal_positive) {
  s21_decimal result;
  int src = 12345;
  int error = s21_from_int_to_decimal(src, &result);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 12345);
  ck_assert_int_eq(result.bits[1], 0);
  ck_assert_int_eq(result.bits[2], 0);
  ck_assert_int_eq(s21_get_sign(result), 0);
  ck_assert_int_eq(s21_get_scale(result), 0);
}
END_TEST

START_TEST(test_from_int_to_decimal_negative) {
  s21_decimal result;
  int src = -9876;
  int error = s21_from_int_to_decimal(src, &result);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 9876);
  ck_assert_int_eq(result.bits[1], 0);
  ck_assert_int_eq(result.bits[2], 0);
  ck_assert_int_eq(s21_get_sign(result), 1);
  ck_assert_int_eq(s21_get_scale(result), 0);
}
END_TEST

START_TEST(float_to_decimal_overflow_large) {
  s21_decimal result;
  // переполнение мантиссы при умножении на 10^n
  float input = 8.0e28f;
  int status = s21_from_float_to_decimal(input, &result);
  // ошибка конвертации (слишком большое число)
  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(float_to_decimal_small_scale_with_rounding) {
  s21_decimal result;
  s21_decimal expected = {{123457, 0, 0, 0}}; // 1.234567e-23 -> scale=29, diff=1. 1234567/10=123456 rem 7.
  s21_set_scale(&expected, 28);

  float input = 1.234567e-23f;
  int status = s21_from_float_to_decimal(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(result, expected), 1);
}
END_TEST

START_TEST(float_to_decimal_exact_7_digits) {
  s21_decimal result;
  s21_decimal expected;
  float input = 12345.67f;
 
  s21_from_int_to_decimal(1234567, &expected);
  s21_set_scale(&expected, 2);

  int status = s21_from_float_to_decimal(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(result, expected), 1);
}
END_TEST

START_TEST(float_to_decimal_min_boundary) {
    s21_decimal result;
    s21_decimal expected = {{1, 0, 0, 0}};
    s21_set_scale(&expected, 28);
    
    float input = 1e-28f;
    int status = s21_from_float_to_decimal(input, &result);

    ck_assert_int_eq(status, 0);
    // После всех делений и округлений, 1.000000e-28 должно стать 1 с scale=28
    ck_assert_int_eq(s21_is_equal(result, expected), 1);
}
END_TEST


START_TEST(test_from_int_to_decimal_zero) {
  s21_decimal result;
  int src = 0;
  int error = s21_from_int_to_decimal(src, &result);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 0);
  ck_assert_int_eq(result.bits[1], 0);
  ck_assert_int_eq(result.bits[2], 0);
  ck_assert_int_eq(s21_get_sign(result), 0);  // Знак 0 по умолчанию 0
  ck_assert_int_eq(s21_get_scale(result), 0);
}
END_TEST

START_TEST(test_from_int_to_decimal_int_max) {
  s21_decimal result;
  int src = INT_MAX;  // 2147483647
  int error = s21_from_int_to_decimal(src, &result);

  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq((unsigned int)result.bits[0], (unsigned int)INT_MAX);
  ck_assert_int_eq(result.bits[1], 0);
  ck_assert_int_eq(result.bits[2], 0);
  ck_assert_int_eq(s21_get_sign(result), 0);
  ck_assert_int_eq(s21_get_scale(result), 0);
}
END_TEST

START_TEST(test_from_int_to_decimal_int_min) {
  s21_decimal result;
  int src = INT_MIN;  // -2147483648
  int error = s21_from_int_to_decimal(src, &result);

  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq((unsigned int)result.bits[0], (unsigned int)INT_MAX + 1U);
  ck_assert_int_eq(result.bits[1], 0);
  ck_assert_int_eq(result.bits[2], 0);
  ck_assert_int_eq(s21_get_sign(result), 1);
  ck_assert_int_eq(s21_get_scale(result), 0);
}
END_TEST

START_TEST(test_from_int_to_decimal_null_dst) {
  int src = 123;
  int error = s21_from_int_to_decimal(src, NULL);
  ck_assert_int_eq(error, 1);  // Ожидаем ошибку
}
END_TEST

// --- Тесты для s21_from_decimal_to_int ---
START_TEST(test_from_decimal_to_int_positive) {
  s21_decimal src;
  s21_null_decimal(&src);
  src.bits[0] = 12345;
  int dst;
  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, 12345);
}
END_TEST

START_TEST(test_from_decimal_to_int_negative) {
  s21_decimal src;
  s21_null_decimal(&src);
  src.bits[0] = 9876;
  s21_set_sign(&src, 1);
  int dst;
  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, -9876);
}
END_TEST

START_TEST(test_from_decimal_to_int_truncate_positive) {
  s21_decimal src;
  s21_null_decimal(&src);
  src.bits[0] = 123456;  // 123.456
  s21_set_scale(&src, 3);
  int dst;
  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, 123);  // Ожидаем усечение
}
END_TEST

START_TEST(test_from_decimal_to_int_truncate_negative) {
  s21_decimal src;
  s21_null_decimal(&src);
  src.bits[0] = 98765;  // -98.765
  s21_set_sign(&src, 1);
  s21_set_scale(&src, 3);
  int dst;
  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, -98);  // Ожидаем усечение
}
END_TEST

START_TEST(test_from_decimal_to_int_zero) {
  s21_decimal src;
  s21_null_decimal(&src);  // Это 0
  int dst;
  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, 0);
}
END_TEST

START_TEST(test_from_decimal_to_int_overflow_positive) {
  s21_decimal src;
  s21_null_decimal(&src);
  src.bits[0] = INT_MAX;
  src.bits[0]++;  // Сделать чуть больше INT_MAX
  // Если INT_MAX это 0x7FFFFFFF, то src.bits[0] = 0x80000000
  // Это число помещается в unsigned int, но не в int
  int dst;
  int error = s21_from_decimal_to_int(src, &dst);
  ck_assert_int_eq(error, 1);  // Ожидаем ошибку переполнения
}
END_TEST

START_TEST(test_from_decimal_to_int_overflow_negative) {
  s21_decimal src;
  s21_null_decimal(&src);
  src.bits[0] = (unsigned int)INT_MAX + 1U;  // Модуль INT_MIN
  src.bits[0]++;  // чуть больше по модулю, чем INT_MIN
  s21_set_sign(&src, 1);
  int dst;
  int error = s21_from_decimal_to_int(src, &dst);
  ck_assert_int_eq(error, 1);  // Ожидаем ошибку переполнения
}
END_TEST

START_TEST(test_from_decimal_to_int_overflow_large_mantissa_1) {
  s21_decimal src;
  s21_null_decimal(&src);
  src.bits[1] = 1;  // Это число очевидно больше INT_MAX
  int dst;
  int error = s21_from_decimal_to_int(src, &dst);
  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_from_decimal_to_int_overflow_large_mantissa_2) {
  s21_decimal src;
  s21_null_decimal(&src);
  src.bits[2] = 1;  // Это число еще больше
  int dst;
  int error = s21_from_decimal_to_int(src, &dst);
  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_from_decimal_to_int_null_dst) {
  s21_decimal src;
  s21_null_decimal(&src);
  src.bits[0] = 123;
  int error = s21_from_decimal_to_int(src, NULL);
  ck_assert_int_eq(error, 1);
}
END_TEST

// --- Тесты для s21_from_float_to_decimal ---
// Для float тесты сложнее из-за точности.
// Нужно сравнивать результат с ожидаемым s21_decimal.

// Вспомогательная функция для создания s21_decimal для тестов float
s21_decimal create_decimal(unsigned int b0, unsigned int b1, unsigned int b2,
                           int sign, int scale) {
  s21_decimal d;
  s21_null_decimal(&d);
  d.bits[0] = b0;
  d.bits[1] = b1;
  d.bits[2] = b2;
  s21_set_sign(&d, sign);
  s21_set_scale(&d, scale);
  return d;
}

// Вспомогательная функция для сравнения двух s21_decimal
// Возвращает 1 если равны, 0 если нет.
// Для тестов лучше использовать ck_assert_int_eq(s21_is_equal(res, exp), 1);
// Но эта функция может быть полезна для отладки, почему они не равны.
int are_decimals_equal(s21_decimal d1, s21_decimal d2) {
  return d1.bits[0] == d2.bits[0] && d1.bits[1] == d2.bits[1] &&
         d1.bits[2] == d2.bits[2] &&
         d1.bits[3] == d2.bits[3];  // bits[3] включает знак и масштаб
}

START_TEST(test_from_float_to_decimal_simple_positive) {
  s21_decimal result;
  float src = 123.456f;
  // Ожидаемый результат: 123456, scale 3. sprintf("%.6e", 123.456) ->
  // "1.234560e+02" mantissa_ll = 1234560, exp = 2, frac_digits = 6
  // decimal_scale = 6 - 2 = 4.
  // result: 1234560, scale 4 => 123.4560
  s21_decimal expected = create_decimal(1234560, 0, 0, 0, 4);
  int error = s21_from_float_to_decimal(src, &result);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(are_decimals_equal(result, expected), 1);
  // или лучше: ck_assert_int_eq(s21_is_equal(result, expected), 1);
}
END_TEST

START_TEST(test_from_float_to_decimal_simple_negative) {
  s21_decimal result;
  float src = -98.765f;
  // sprintf("%.6e", 98.765) -> "9.876500e+01"
  // mantissa_ll = 9876500, exp = 1, frac_digits = 6
  // decimal_scale = 6 - 1 = 5.
  // result: 9876500, scale 5, sign 1 => -98.76500
  s21_decimal expected = create_decimal(9876500, 0, 0, 1, 5);
  int error = s21_from_float_to_decimal(src, &result);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(are_decimals_equal(result, expected), 1);
}
END_TEST

START_TEST(test_from_float_to_decimal_zero) {
  s21_decimal result;
  float src = 0.0f;
  s21_decimal expected = create_decimal(0, 0, 0, 0, 0);
  int error = s21_from_float_to_decimal(src, &result);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(are_decimals_equal(result, expected), 1);
}
END_TEST

START_TEST(test_from_float_to_decimal_neg_zero) {
  s21_decimal result;
  float src = -0.0f;
  s21_decimal expected =
      create_decimal(0, 0, 0, 1, 0);  // Знак должен сохраниться
  int error = s21_from_float_to_decimal(src, &result);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(are_decimals_equal(result, expected), 1);
}
END_TEST

START_TEST(test_from_float_to_decimal_precision_7_digits) {
  s21_decimal result;
  float src = 12345.6789f;
  // sprintf("%.6e", 12345.6789) -> "1.234568e+04" (округление до 7 значащих)
  // mantissa_ll = 1234568, exp = 4, frac_digits = 6
  // decimal_scale = 6 - 4 = 2.
  // result: 1234568, scale 2 => 12345.68
  s21_decimal expected = create_decimal(1234568, 0, 0, 0, 2);
  int error = s21_from_float_to_decimal(src, &result);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(are_decimals_equal(result, expected), 1);
}
END_TEST

START_TEST(test_from_float_to_decimal_very_small_error) {
  s21_decimal result;
  float src = 1e-29f;  // Меньше минимально допустимого 1e-28
  // Ожидаем ошибку, result должен быть 0.0 со знаком src
  s21_decimal expected = create_decimal(0, 0, 0, 0, 0);  // src положительный
  int error = s21_from_float_to_decimal(src, &result);

  ck_assert_int_eq(error, 1);
  ck_assert_int_eq(are_decimals_equal(result, expected),
                   1);  // dst должен быть 0
}
END_TEST

START_TEST(test_from_float_to_decimal_very_small_neg_error) {
  s21_decimal result;
  float src = -1e-30f;
  s21_decimal expected = create_decimal(0, 0, 0, 1, 0);  // src отрицательный
  int error = s21_from_float_to_decimal(src, &result);

  ck_assert_int_eq(error, 1);
  ck_assert_int_eq(are_decimals_equal(result, expected), 1);
}
END_TEST

START_TEST(test_from_float_to_decimal_max_representable_no_overflow) {
  s21_decimal result;
  // "7.922816e+28" (7922816 * 10^22)
  // sprintf: "7.922816e+28"
  // mantissa_ll = 7922816, exp=28, frac_digits=6
  // decimal_scale = 6 - 28 = -22
  // dst->bits[0] = 7922816. Умножаем на 10^22.
  // Это должно поместиться в 96 бит.
  float src = 7.922816e+28f;
  s21_decimal expected;
  s21_null_decimal(&expected);
  expected.bits[0] = 0x00000000;
  expected.bits[1] = 0x00000000;
  expected.bits[2] = 0x00000000;
  int error = s21_from_float_to_decimal(src, &result);
  ck_assert_int_eq(error, 0);
  // проверка на конкретные биты?
  // ck_assert_uint_eq(result.bits[0], EXPECTED_B0_FOR_7e28);
  // ck_assert_uint_eq(result.bits[1], EXPECTED_B1_FOR_7e28);
  // ck_assert_uint_eq(result.bits[2], EXPECTED_B2_FOR_7e28);
  // ck_assert_int_eq(s21_get_scale(result), 0);
  // ck_assert_int_eq(s21_get_sign(result), 0);
}
END_TEST

START_TEST(test_from_float_to_decimal_too_large_error) {
  s21_decimal result;
  float src = 8e+28f;  // Больше максимального 7.922...e28
  int error = s21_from_float_to_decimal(src, &result);
  ck_assert_int_eq(error, 1);
  // result должен быть 0.0 по спецификации (но это не указано явно для >
  // max_float)
  s21_decimal expected_zero = create_decimal(0, 0, 0, 0, 0);
  ck_assert_int_eq(are_decimals_equal(result, expected_zero), 1);
}
END_TEST

START_TEST(test_from_float_to_decimal_nan) {
  s21_decimal result;
  float src = NAN;
  int error = s21_from_float_to_decimal(src, &result);
  ck_assert_int_eq(error, 1);
  s21_decimal expected_zero = create_decimal(0, 0, 0, 0, 0);
  ck_assert_int_eq(are_decimals_equal(result, expected_zero), 1);
}
END_TEST

START_TEST(test_from_float_to_decimal_inf) {
  s21_decimal result;
  float src = INFINITY;
  int error = s21_from_float_to_decimal(src, &result);
  ck_assert_int_eq(error, 1);
  s21_decimal expected_zero = create_decimal(0, 0, 0, 0, 0);
  ck_assert_int_eq(are_decimals_equal(result, expected_zero), 1);
}
END_TEST

START_TEST(test_from_float_to_decimal_null_dst) {
  float src = 123.45f;
  int error = s21_from_float_to_decimal(src, NULL);
  ck_assert_int_eq(error, 1);
}
END_TEST

// --- Тесты для s21_from_decimal_to_float ---
#define FLOAT_EPSILON 1e-6f  // Допустимая погрешность для сравнения float

START_TEST(test_from_decimal_to_float_simple_positive) {
  s21_decimal src = create_decimal(123456, 0, 0, 0, 3);  // 123.456
  float dst;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_lt(fabsf(dst - 123.456f), FLOAT_EPSILON);
}
END_TEST

START_TEST(test_from_decimal_to_float_simple_negative) {
  s21_decimal src = create_decimal(98765, 0, 0, 1, 2);  // -987.65
  float dst;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_lt(fabsf(dst - (-987.65f)), FLOAT_EPSILON);
}
END_TEST

START_TEST(test_from_decimal_to_float_zero) {
  s21_decimal src = create_decimal(0, 0, 0, 0, 0);
  float dst;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, 0.0f);
}
END_TEST

START_TEST(test_from_decimal_to_float_neg_zero) {
  s21_decimal src = create_decimal(0, 0, 0, 1, 0);  // -0
  float dst;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, -0.0f);  // Проверка знака нуля
  ck_assert(signbit(dst) != 0);
}
END_TEST

START_TEST(test_from_decimal_to_float_large_number) {
  s21_decimal src;  // Представляет 1.234567e20
  s21_null_decimal(&src);
  // 1234567 * 10^14
  // Это потребует установки bits[0], bits[1], bits[2] соответствующим образом
  src.bits[0] = 1234567;  // Неправильно, нужно умножить на 10^14
  // Допустим, мы правильно заполнили src, чтобы он представлял 1.234567e20
  // Например: 1234567 с scale -14 (но scale не бывает <0)
  // Или: 123456700000000000000 (мантисса), scale 0
  // Это очень большое число.
  // возьмем что-то, что точно помещается в bits[0] и bits[1]
  // 1.234567 * 10^10 == 12345670000
  s21_from_int_to_decimal(1234567, &src);  // 1234567, scale 0
  for (int i = 0; i < 10; ++i)
    s21_helper_multiply_mantissa_by_10(
        &src);  // 1.234567e16, scale 0
                // Это слишком много для int,
                // так что from_int_to_decimal не поможет
                // создать такое большое число легко.
  // Лучше создать вручную:
  s21_null_decimal(&src);
  src.bits[0] = 0xB5E620F4;  // Примерные значения для 1.23e15
  src.bits[1] = 0x000462D5;
  src.bits[2] = 0;
  // s21_set_scale(&src, 0); // Предположим, это 1.234567 * 10^15
  float dst;
  int error = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(error, 0);
  // Ожидаемое значение будет с потерей точности
  ck_assert_float_lt(
      fabsf(dst - 1.234567e15f),
      1e15f * FLOAT_EPSILON * 100);  // Больший эпсилон для больших чисел
}
END_TEST

START_TEST(test_from_decimal_to_float_max_scale) {
  s21_decimal src = create_decimal(1, 0, 0, 0, 28);  // 1e-28
  float dst;
  int error = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_float_lt(fabsf(dst - 1e-28f),
                     1e-28f * FLOAT_EPSILON * 10);  // Относительная погрешность
}
END_TEST

START_TEST(test_from_decimal_to_float_max_decimal_val) {
  s21_decimal src;  // Максимальное значение s21_decimal
  src.bits[0] = 0xFFFFFFFF;
  src.bits[1] = 0xFFFFFFFF;
  src.bits[2] = 0xFFFFFFFF;
  s21_set_sign(&src, 0);
  s21_set_scale(&src, 0);  // ~7.9228e28
  float dst;
  int error = s21_from_decimal_to_float(src, &dst);
  // printf("DEBUG: test_from_decimal_to_float_max_decimal_val - dst = %e\n",
  // dst);
  ck_assert_int_eq(error, 0);
  // Ожидаем, что dst будет близко к FLT_MAX или ~7.9228e28f
  // Точное значение float будет с потерей точности.
  ck_assert(dst > 7.9e28f && dst < 8.0e28f);  // Грубая проверка
  ck_assert_float_lt(fabsf(dst - 7.9228162514264337593543950335e+28f),
                     7.9e28f * FLOAT_EPSILON * 1000);
}
END_TEST

START_TEST(test_from_decimal_to_float_min_decimal_val) {
  s21_decimal src;  // Минимальное значение s21_decimal
  src.bits[0] = 0xFFFFFFFF;
  src.bits[1] = 0xFFFFFFFF;
  src.bits[2] = 0xFFFFFFFF;
  s21_set_sign(&src, 1);   // Отрицательный
  s21_set_scale(&src, 0);  // ~ -7.9228e28
  float dst;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_lt(fabsf(dst - (-7.9228162514264337593543950335e+28f)),
                     7.9e28f * FLOAT_EPSILON * 1000);
}
END_TEST

START_TEST(test_from_decimal_to_float_null_dst) {
  s21_decimal src = create_decimal(123, 0, 0, 0, 0);
  int error = s21_from_decimal_to_float(src, NULL);
  ck_assert_int_eq(error, 1);
}
END_TEST

// --- Test Suite Setup ---
Suite *s21_decimal_converters_suite(void) {
  Suite *s;
  TCase *tc_core;

  s = suite_create("s21_decimal_converters");
  tc_core = tcase_create("Core");

  // Тесты для s21_from_int_to_decimal
  tcase_add_test(tc_core, test_from_int_to_decimal_positive);
  tcase_add_test(tc_core, test_from_int_to_decimal_negative);
  tcase_add_test(tc_core, test_from_int_to_decimal_zero);
  tcase_add_test(tc_core, test_from_int_to_decimal_int_max);
  tcase_add_test(tc_core, test_from_int_to_decimal_int_min);
  tcase_add_test(tc_core, test_from_int_to_decimal_null_dst);
  tcase_add_test(tc_core, float_to_decimal_overflow_large);
  tcase_add_test(tc_core, float_to_decimal_small_scale_with_rounding);
  tcase_add_test(tc_core, float_to_decimal_exact_7_digits);
  tcase_add_test(tc_core, float_to_decimal_min_boundary);

  // Тесты для s21_from_decimal_to_int
  tcase_add_test(tc_core, test_from_decimal_to_int_positive);
  tcase_add_test(tc_core, test_from_decimal_to_int_negative);
  tcase_add_test(tc_core, test_from_decimal_to_int_truncate_positive);
  tcase_add_test(tc_core, test_from_decimal_to_int_truncate_negative);
  tcase_add_test(tc_core, test_from_decimal_to_int_zero);
  tcase_add_test(tc_core, test_from_decimal_to_int_overflow_positive);
  tcase_add_test(tc_core, test_from_decimal_to_int_overflow_negative);
  tcase_add_test(tc_core, test_from_decimal_to_int_overflow_large_mantissa_1);
  tcase_add_test(tc_core, test_from_decimal_to_int_overflow_large_mantissa_2);
  tcase_add_test(tc_core, test_from_decimal_to_int_null_dst);

  // Тесты для s21_from_float_to_decimal
  tcase_add_test(tc_core, test_from_float_to_decimal_simple_positive);
  tcase_add_test(tc_core, test_from_float_to_decimal_simple_negative);
  tcase_add_test(tc_core, test_from_float_to_decimal_zero);
  tcase_add_test(tc_core, test_from_float_to_decimal_neg_zero);
  tcase_add_test(tc_core, test_from_float_to_decimal_precision_7_digits);
  tcase_add_test(tc_core, test_from_float_to_decimal_very_small_error);
  tcase_add_test(tc_core, test_from_float_to_decimal_very_small_neg_error);
  tcase_add_test(tc_core,
                 test_from_float_to_decimal_max_representable_no_overflow);
  tcase_add_test(tc_core, test_from_float_to_decimal_too_large_error);
  tcase_add_test(tc_core, test_from_float_to_decimal_nan);
  tcase_add_test(tc_core, test_from_float_to_decimal_inf);
  tcase_add_test(tc_core, test_from_float_to_decimal_null_dst);

  // Тесты для s21_from_decimal_to_float
  tcase_add_test(tc_core, test_from_decimal_to_float_simple_positive);
  tcase_add_test(tc_core, test_from_decimal_to_float_simple_negative);
  tcase_add_test(tc_core, test_from_decimal_to_float_zero);
  tcase_add_test(tc_core, test_from_decimal_to_float_neg_zero);
  tcase_add_test(tc_core, test_from_decimal_to_float_large_number);
  tcase_add_test(tc_core, test_from_decimal_to_float_max_scale);
  tcase_add_test(tc_core, test_from_decimal_to_float_max_decimal_val);
  tcase_add_test(tc_core, test_from_decimal_to_float_min_decimal_val);
  tcase_add_test(tc_core, test_from_decimal_to_float_null_dst);

  suite_add_tcase(s, tc_core);
  return s;
}
