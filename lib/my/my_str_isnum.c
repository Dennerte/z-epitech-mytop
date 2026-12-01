/*
** EPITECH PROJECT, 2025
** my_str_isnum
** File description:
** Function that returns 1 if the string only contains numbers,
** otherwise 0
*/

int my_str_isnum(char const *str)
{
    int i = 0;

    while (str[i] != '\0') {
        if (str[i] >= '0' && str[i] <= '9') {
            i++;
        } else {
            return 0;
        }
    }
    return 1;
}
