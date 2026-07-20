#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <inttypes.h>
#include <arpa/inet.h>

static int read_file(const char *file_name, uint32_t *value)
{
    FILE *fp = fopen(file_name, "rb");
    if (fp == NULL) return -1;

    uint32_t network_value;

    size_t read_size = fread(&network_value, 1, sizeof(network_value), file);
    if (read_size != sizeof(network_value)) {
        fprintf(stderr, "file size is unavailable (required 4 bytes)")
        fclose(file);
        return -1;
    }

    fclose(fp);

    *value = ntohl(network_value);

    return 0;
}

int main(int argc, char *argv[])
{
    if (argc < 3) return -1;

    uint32_t sum = 0;

    for (int i = 1; i < argc; ++i) {
        uint32_t value;

        if (read_file(argv[i], &value) != 0) return -1;
        if (i > 1) printf(" + ");

        printf("%" PRIu32 "(0x%08" PRIx32 ")", value, value);
        sum += value;
    }

    printf(" = %" PRIu32 "(0x%08" PRIx32 ")\n", sum, sum);

    return 0;
}