#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <inttypes.h>
#include <arpa/inet.h>

static int read_ntohl(const char *file_name, uint32_t *val)
{
    FILE *fp = fopen(file_name, "rb");
    if (fp == NULL) return -1;

    uint32_t net_val;

    size_t read_size = fread(&net_val, 1, sizeof(net_val), fp);
    if (read_size != sizeof(net_val)) {
        fprintf(stderr, "file size is unavailable (required 4 bytes)\n");
        fclose(fp);
        return -1;
    }

    fclose(fp);

    *val = ntohl(net_val);

    return 0;
}

int main(int argc, char *argv[])
{
    if (argc < 3) return -1;

    uint32_t sum = 0;

    for (int i = 1; i < argc; ++i) {
        uint32_t value;

        if (read_ntohl(argv[i], &value) != 0) return -1;
        if (i > 1) printf(" + ");

        printf("%" PRIu32 "(0x%08" PRIx32 ")", value, value);
        sum += value;
    }

    printf(" = %" PRIu32 "(0x%08" PRIx32 ")\n", sum, sum);

    return 0;
}