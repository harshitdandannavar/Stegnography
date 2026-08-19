#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "decode.h"

int main(int argc, char *argv[])
{
    EncodeInfo encinfo;
    DecodeInfo decinfo;
    int ret = check_operation_type(argv);
    if (ret == e_encode)
    {
        if (argc >= 4 && argc <= 5)
        {
            if (read_and_validate_encode_args(argv, &encinfo) == e_failure)
            {
                printf("error\n");
                return e_failure;
            }
            if (do_encoding(&encinfo) == e_failure)
            {
                printf("error\n");
                return e_failure;
            }
        }
        printf("Encoding done\n");
    }
    if (ret == e_decode)
    {
        if (argc >= 3 && argc <= 4)
        {
            if (read_and_validate_decode_args(argv, &decinfo) == e_failure)
            {
                printf("error\n");
                return e_failure;
            }
            if (do_decoding(&decinfo) == e_failure)
            {
                printf("error\n");
                return e_failure;
            }
        }
        printf("Decoding done\n");
    }
}
OperationType check_operation_type(char *argv[])
{
    if (strcmp(argv[1], "-e") == 0)
    {
        printf("Encoding started\n");
        return e_encode;
    }
    else if (strcmp(argv[1], "-d") == 0)
    {
        printf("Decoding started\n");
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}
