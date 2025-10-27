// Minimal FFmpeg sample: print the libavformat build information.
#include <stdio.h>

#include <libavformat/avformat.h>

int main(void)
{
    unsigned version = avformat_version();
    unsigned major = version >> 16;
    unsigned minor = (version >> 8) & 0xFF;
    unsigned micro = version & 0xFF;

    printf("libavformat v%u.%u.%u\n", major, minor, micro);
    printf("Configuration: %s\n", avformat_configuration());
    printf("License: %s\n", avformat_license());

    return 0;
}
