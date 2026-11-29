// Лабораторна 7: Decode the QR-Code
#include <stdio.h>

// Перевіряємо службова чи ні
int isService(int row, int col)
{
    if (row <= 8 && col <= 8) return 1;
    if (row <= 8 && col >= 13) return 1;
    if (row >= 13 && col <= 8) return 1;
    if (row == 6 || col == 6) return 1;
    return 0;
}

const char *scanner(int qrcode[21][21])
{
    static char result[20];
    int bits[76];           
    int count = 0;

    // 1. Зчитуємо біти зигзагом
    int col = 20;
    int up = 1;

    while (col > 0 && count < 76)
    {
        if (col == 6) col = 5; //пропуск колонки синхронізації

        for (int k = 0; k < 21; k++)
        {
            int row;
            if (up == 1) row = 20 - k;
            else row = k;
            for (int c = col; c >= col - 1; c--)
            {
                if (isService(row, c) == 0 && count < 76)
                {
                    int bit = qrcode[row][c];
                    // маска 0: якщо (row + c) парне - інвертуємо біт
                    if ((row + c) % 2 == 0) bit = 1 - bit;
                    bits[count] = bit;
                    count++;
                }
            }
        }

        up = 1 - up;
        col -= 2;    // наступна пара колонок
    }

    // 2. Перші 4 біти - режим (0100), пропускаємо
    int pos = 4;

    // 3. Наступні 8 бітів - довжина повідомлення
    int length = 0;
    for (int i = 0; i < 8; i++)
    {
        length = length * 2 + bits[pos];
        pos++;
    }

    // 4. Далі length символів по 8 бітів
    for (int n = 0; n < length; n++)
    {
        int code = 0;
        for (int i = 0; i < 8; i++)
        {
            code = code * 2 + bits[pos];
            pos++;
        }
        result[n] = (char)code;
    }
    result[length] = '\0';
    return result;
}