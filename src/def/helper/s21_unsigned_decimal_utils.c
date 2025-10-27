#include "s21_unsigned_decimal_utils.h"

#include <string.h>  // Для memset и memcpy

/**
 * @brief Инициализирует s21_unsigned_decimal нулями.
 */
void s21_unsigned_null_decimal(s21_unsigned_decimal *dst) {
  if (dst) {
    memset(dst, 0, sizeof(s21_unsigned_decimal));
  }
}

/**
 * @brief Копирует мантиссу из s21_decimal в s21_unsigned_decimal.
 */
void s21_unsigned_copy_from_decimal(s21_decimal src,
                                    s21_unsigned_decimal *dst) {
  if (dst) {
    s21_unsigned_null_decimal(dst);
    memcpy(dst->bits, src.bits, sizeof(unsigned int) * 3);
  }
}

/**
 * @brief Копирует мантиссу из s21_unsigned_decimal в s21_decimal.
 *        Предполагается, что старшие биты usrc равны 0.
 */
void s21_unsigned_copy_to_decimal(s21_unsigned_decimal usrc, s21_decimal *dst) {
  if (dst) {
    // Не вызываем s21_null_decimal, чтобы не затереть scale и sign.
    // Копируем только младшие 3 int'а.
    memcpy(dst->bits, usrc.bits, sizeof(unsigned int) * 3);
  }
}

/**
 * @brief Складывает два 256-битных числа (value_1 + value_2).
 * @return 0 - OK, 1 - переполнение.
 */
int s21_unsigned_add(s21_unsigned_decimal value_1, s21_unsigned_decimal value_2,
                     s21_unsigned_decimal *result) {
  if (!result) {
    return 1;
  }

  unsigned int carry = 0;
  for (int i = 0; i < 8; i++) {
    unsigned long long sum =
        (unsigned long long)value_1.bits[i] + value_2.bits[i] + carry;
    result->bits[i] = (unsigned int)sum;
    carry = (unsigned int)(sum >> 32);
  }

  return carry;  // 0 - OK, 1 - Overflow
}

/**
 * @brief Умножает 256-битное число на 10.
 * @return 0 - OK, 1 - переполнение.
 */
int s21_unsigned_multiply_by_10(s21_unsigned_decimal *udst) {
  if (!udst) return 1;

  s21_unsigned_decimal result = {0};
  unsigned long long carry = 0;

  for (int i = 0; i < 8; i++) {
    unsigned long long product =
        (unsigned long long)udst->bits[i] * 10ULL + carry;
    result.bits[i] = (unsigned int)product;
    carry = product >> 32;
  }

  if (carry > 0) return 1;  // Переполнение
  *udst = result;
  return 0;
}

/**
 * @brief Делит 256-битное число на 10.
 * @return 0 - OK, 1 - ошибка (NULL указатель).
 */
int s21_unsigned_divide_by_10(s21_unsigned_decimal *udst, int *out_remainder) {
  if (!udst || !out_remainder) return 1;

  unsigned long long current_part = 0;
  // Итерируемся от старших битов к младшим
  for (int i = 7; i >= 0; --i) {
    current_part = (current_part << 32) + udst->bits[i];
    udst->bits[i] = (unsigned int)(current_part / 10ULL);
    current_part %= 10ULL;
  }
  *out_remainder = (int)current_part;
  return 0;  // OK
}

/**
 * @brief Проверяет, является ли мантисса s21_unsigned_decimal нулевой.
 */
int s21_unsigned_is_zero(s21_unsigned_decimal val) {
  for (int i = 0; i < 8; i++) {
    if (val.bits[i] != 0) {
      return 0;  // Не ноль
    }
  }
  return 1;  // Ноль
}

/**
 * @brief Проверяет, помещается ли s21_unsigned_decimal в s21_decimal.
 */
int s21_unsigned_fits_in_decimal(s21_unsigned_decimal val) {
  // Проверяем, что биты с 3-го по 7-й равны нулю
  for (int i = 3; i < 8; i++) {
    if (val.bits[i] != 0) {
      return 0;  // Не помещается
    }
  }
  return 1;  // Помещается
}

// =====================================================================
//      ПОЛНОЦЕННЫЕ РЕАЛИЗАЦИИ АРИФМЕТИКИ ДЛЯ БОЛЬШИХ ЧИСЕЛ
// =====================================================================

/**
 * @brief Умножает две 96-битные мантиссы, получая 192-битный результат.
 *
 * Алгоритм имитирует умножение "в столбик". Каждый 32-битный блок первого
 * числа умножается на каждый 32-битный блок второго. Частичные произведения
 * затем суммируются с учетом сдвигов.
 *
 * @param value_1 Указатель на первый 96-битный сомножитель (используются
 * bits[0-2]).
 * @param value_2 Указатель на второй 96-битный сомножитель (используются
 * bits[0-2]).
 * @param product Указатель на 192-битный результат (записывается в bits[0-5]).
 * @return int 0 - всегда OK.
 */
int s21_unsigned_multiply_mantissas(s21_unsigned_decimal *value_1,
                                    s21_unsigned_decimal *value_2,
                                    s21_unsigned_decimal *product) {
  s21_unsigned_null_decimal(product);
  for (int i = 0; i < 3; i++) {
    if (value_1->bits[i] == 0) continue;
    unsigned int carry = 0;
    for (int j = 0; j < 3; j++) {
      unsigned long long temp_prod =
          (unsigned long long)value_1->bits[i] * value_2->bits[j] +
          product->bits[i + j] + carry;
      product->bits[i + j] = (unsigned int)temp_prod;
      carry = (unsigned int)(temp_prod >> 32);
    }
    // Распространяем оставшийся перенос дальше
    if (carry > 0 && (i + 3) < 8) {
      product->bits[i + 3] += carry;
    }
  }
  return 0;
}

// --- Вспомогательные функции для длинного деления (локальные) ---

// Сравнивает два s21_unsigned_decimal. Возвращает:
// > 0 если a > b
// < 0 если a < b
// = 0 если a == b
static int s21_unsigned_compare(s21_unsigned_decimal a,
                                s21_unsigned_decimal b) {
  for (int i = 7; i >= 0; i--) {
    if (a.bits[i] != b.bits[i]) {
      return (a.bits[i] > b.bits[i]) ? 1 : -1;
    }
  }
  return 0;
}

// Вычитает b из a (a - b) и сохраняет в a.
// Возвращает 1 при ошибке (a < b), иначе 0.
// Исправленная функция вычитания
int s21_unsigned_subtract(s21_unsigned_decimal *a, s21_unsigned_decimal b) {
  int borrow = 0;
  for (int i = 0; i < 8; i++) {
    unsigned long long a_val = a->bits[i];
    unsigned long long b_val = b.bits[i] + borrow;

    if (a_val < b_val) {
      a->bits[i] = (unsigned int)(a_val + (1ULL << 32) - b_val);
      borrow = 1;
    } else {
      a->bits[i] = (unsigned int)(a_val - b_val);
      borrow = 0;
    }
  }
  return borrow;  // 1 если результат отрицательный
}

// Сдвигает s21_unsigned_decimal на 1 бит влево. Возвращает бит, который
// "выпал".
static int s21_unsigned_shift_left(s21_unsigned_decimal *a) {
  int top_bit = (a->bits[7] & 0x80000000U) != 0;
  for (int i = 7; i > 0; i--) {
    a->bits[i] = (a->bits[i] << 1) | ((a->bits[i - 1] & 0x80000000U) >> 31);
  }
  a->bits[0] <<= 1;
  return top_bit;
}

// Получает значение бита в указанной позиции (0-255).
static int s21_unsigned_get_bit(s21_unsigned_decimal a, int pos) {
  if (pos < 0 || pos > 255) return 0;
  int word_idx = pos / 32;
  int bit_idx = pos % 32;
  return (a.bits[word_idx] & (1U << bit_idx)) != 0;
}

// Устанавливает бит в 1 в указанной позиции (0-255).
static void s21_unsigned_set_bit(s21_unsigned_decimal *a, int pos) {
  if (pos >= 0 && pos <= 255) {
    int word_idx = pos / 32;
    int bit_idx = pos % 32;
    a->bits[word_idx] |= (1U << bit_idx);
  }
}

/**
 * @brief Выполняет деление 256-битного числа на 256-битное.
 *
 * Реализует алгоритм двоичного деления с восстановлением.
 * 1. Инициализируем частное (quotient) и остаток (remainder) нулями.
 * 2. Итерируемся по битам делимого (dividend) от старшего к младшему.
 * 3. На каждом шаге:
 *    а) Сдвигаем остаток влево на 1 бит.
 *    б) "Сносим" следующий бит из делимого в младший бит остатка.
 *    в) Если остаток >= делитель:
 *       - Вычитаем делитель из остатка.
 *       - Устанавливаем соответствующий бит в частном в 1.
 *
 * @param udividend Делимое.
 * @param udivisor Делитель.
 * @param uquotient Указатель для сохранения частного.
 * @param uremainder Указатель для сохранения остатка.
 * @return int 0 - OK, 3 - деление на ноль.
 */
int s21_unsigned_long_division(s21_unsigned_decimal udividend,
                               s21_unsigned_decimal udivisor,
                               s21_unsigned_decimal *uquotient,
                               s21_unsigned_decimal *uremainder) {
  s21_unsigned_null_decimal(uquotient);
  s21_unsigned_null_decimal(uremainder);

  if (s21_unsigned_is_zero(udivisor)) {
    return 3;  // Division by zero
  }

  // Деление занимает до 256 итераций (по одной на каждый бит делимого)
  for (int i = 255; i >= 0; i--) {
    // 1. Сдвигаем остаток влево
    s21_unsigned_shift_left(uremainder);

    // 2. "Сносим" следующий бит из делимого в остаток
    if (s21_unsigned_get_bit(udividend, i)) {
      uremainder->bits[0] |= 1;
    }

    // 3. Сравниваем остаток с делителем
    if (s21_unsigned_compare(*uremainder, udivisor) >= 0) {
      // Если остаток >= делитель, вычитаем и ставим 1 в частное
      s21_unsigned_subtract(uremainder, udivisor);
      s21_unsigned_set_bit(uquotient, i);
    }
  }

  return 0;  // OK
}