//
// Created by yan on 10/28/26.
//

#include "../Inc/Util.h"

#include <stddef.h>


void DeleteString(char* str)
{
    for (size_t i = 0; i < sizeof(str); i++)
    {
        str[i] = 0;
    }
}


uint8_t CompareString(char* stringBuffer, char* stringCheck)
{
    while (*stringCheck != '\0')
    {
        if (*stringBuffer != *stringCheck)
        {
            return 0;
        }

        stringBuffer++;
        stringCheck++;
    };
    return 1;
}
