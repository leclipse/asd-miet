#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

typedef uint8_t chess_line_t;

typedef struct {
    uint8_t columns;
    uint16_t diag_left;
    uint16_t diag_right;
} chess_attacks_t;

#define GET_BIT(number, bit) (1u & ((number) >> (bit)))
#define SET_QUEEN(col) (1u << (col))

#define DIAG_LEFT(row, col)  ((row) - (col) + 7)
#define DIAG_RIGHT(row, col) ((row) + (col))

static void chess_print_board(chess_line_t queen_board[8]) {
    for (uint8_t i = 0; i < 8; ++i) {
        for (uint8_t j = 0; j < 8; ++j) {
            printf("[%c]", GET_BIT(queen_board[i], j) ? 'X' : ' ');
        }
        printf("\n");
    }
}

static inline bool chess_can_place(
    const chess_attacks_t *a,
    uint8_t row,
    uint8_t col
) {
    return !(GET_BIT(a->columns, col) |
             GET_BIT(a->diag_left, DIAG_LEFT(row, col)) |
             GET_BIT(a->diag_right, DIAG_RIGHT(row, col)));
}

static inline void chess_place_queen(
    chess_line_t board[8],
    chess_attacks_t *a,
    uint8_t row,
    uint8_t col
) {
    board[row] = SET_QUEEN(col);

    a->columns    |= 1u << col;
    a->diag_left  |= 1u << DIAG_LEFT(row, col);
    a->diag_right |= 1u << DIAG_RIGHT(row, col);
}

static inline void chess_remove_queen(
    chess_line_t board[8],
    chess_attacks_t *a,
    uint8_t row,
    uint8_t col
) {
    board[row] = 0;

    a->columns    ^= 1u << col;
    a->diag_left  ^= 1u << DIAG_LEFT(row, col);
    a->diag_right ^= 1u << DIAG_RIGHT(row, col);
}


uint32_t queen_brute_force(void) {
    uint32_t n_solutions = 0;
    chess_line_t queen_board[8] = {0};

    for (uint32_t i = 0; i < (1ul << 24); ++i) {
        uint32_t combination = i;
        uint8_t columns[8];

        // ставим всех ферзей
        for (int line = 7; line >= 0; --line) {
            columns[line] = combination & 7u;
            queen_board[line] = SET_QUEEN(columns[line]);
            combination >>= 3;
        }

        chess_attacks_t attacks = {0};
        bool valid = true;

        // проверяем расстановку
        for (uint8_t line = 0; line < 8; ++line) {
            uint8_t col = columns[line];

            if (!chess_can_place(&attacks, line, col)) {
                valid = false;
                break;
            }

            chess_place_queen(queen_board, &attacks, line, col);
        }
        // если норм. то выводим
        if (valid) {
            ++n_solutions;
            chess_print_board(queen_board);
            printf("\n");
        }
    }

    return n_solutions;
}

uint32_t queen_solution(void) {
    uint32_t n_solutions = 0;

    chess_line_t queen_board[8] = {0};
    chess_attacks_t attacks = {0};

    int line = 0;

    while (line >= 0) {

        // все ферзи расставлены. мы ушли с последней линии.
        if (line == 8) {
            ++n_solutions;
            chess_print_board(queen_board);
            printf("\n");

            --line; // идём назад
            continue;
        }

        uint8_t col = 0;

        // всегда удаляем ферзя если находим его на текущей линии обработки.

        // Если возвращаемся к установленному ферзю.
        if (queen_board[line] != 0) {

            // Определяем его положение.
            while (!GET_BIT(queen_board[line], col))
                ++col;

            chess_remove_queen(queen_board, &attacks, line, col);
            // Продолжаем с ещё не исследованной позиции.
            ++col;
        }

        // поиск ближайшей доступной позиции по линии.
        for (; col < 8; ++col) {
            if (!chess_can_place(&attacks, line, col))
                continue;

            chess_place_queen(queen_board, &attacks, line, col);
            break;
        }

        // если не удается поставить ферзя, мы перебрали все столбцы в линии
        if (col == 8)
            --line;
        else
            ++line;
    }

    return n_solutions;
}


int main(void) {

    uint32_t n_solutions = queen_solution();

    printf("\n[Total solutions]: %u", n_solutions);

    return EXIT_SUCCESS;
}