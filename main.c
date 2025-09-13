#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "allocator.h"


int
main(void)
{
    char line[1024];

    allocator_init();

    printf("\nHEAP ALLOCATOR\r\n");
    printf(" * Allocate memory using 'malloc <size>'\r\n");
    printf(" * Free memory using 'free <address>'\r\n\n");

    for (;;)
    {
        printf("~$ ");

        if (!fgets(line, sizeof(line), stdin)) break;
        line[strcspn(line, "\n")] = 0;

        if (strncmp(line, "malloc", 6) == 0)
        {
            size_t size = strtoull(line + 6, NULL, 0);
            void *p = allocator_malloc(size);
            printf("Allocated %p\r\n", p);
        }
        else if (strncmp(line, "free", 4) == 0)
        {
            void *p = (void *)strtoull(line + 4, NULL, 0);
            allocator_free(p);
        }
        else if (strncmp(line, "exit", 4) == 0)
        {
            break;
        }
        else
        {
            printf("Unknown command '%s'.\r\n", line);
        }
    }

    return 0;
}
