/**
 * A basic test of the heap alloctor implemented by "allocator.c".
 *
 * Simply allocates and frees a variety of data types to ensure that
 * the heap is functioning as expected.
 */
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "allocator.h"


int
main(void)
{
    int *ints = allocator_malloc(4 * sizeof(int));
    if (ints)
    {

        printf("Expected:");

        for (int i = 0; i < 4; i++)
        {
            ints[i] = i * 10;
            printf(" %d", i * 10);
        }

        printf("\n  Actual: %d %d %d %d\n", ints[0], ints[1], ints[2], ints[3]);
    }
    else
    {
        printf("Failed to allocate ints!\n");
    }

    char *msg = allocator_malloc(20);
    if (msg)
    {
        strcpy(msg, "Hello, World!");
        printf("Expected: 'Hello, World!'\n");
        printf("  Actual: '%s'\n", msg);
    }
    else
    {
        printf("Failed to allocate string!\n");
    }

    double *doubles = allocator_malloc(3 * sizeof(double));
    if (doubles)
    {
        doubles[0] = 3.14;
        doubles[1] = 2.71;
        doubles[2] = 1.41;

        printf("Expected: 3.14 2.71 1.41\n");
        printf("  Actual: %.2f %.2f %.2f\n", doubles[0], doubles[1], doubles[2]);
    }
    else
    {
        printf("Failed to allocate doubles!\n");
    }

    allocator_free(ints);
    printf("Freed ints\n");

    short *shorts = allocator_malloc(5 * sizeof(short));
    if (shorts)
    {
        printf("Expected:");

        for (int i = 0; i < 5; i++)
        {
            shorts[i] = i + 1;
            printf(" %d", i + 1);
        }

        printf("\n  Actual: %d %d %d %d %d\n", shorts[0], shorts[1], shorts[2],
            shorts[3], shorts[4]);
    }
    else
    {
        printf("Failed to allocate shorts!\n");
    }

    allocator_free(msg);
    printf("Freed string\n");

    float *floats = allocator_malloc(2 * sizeof(float));
    if (floats)
    {
        floats[0] = 1.23f;
        floats[1] = 4.56f;

        printf("Expected: 1.23 4.56\n");
        printf("  Actual: %.2f %.2f\n", floats[0], floats[1]);
    }
    else
    {
        printf("Failed to allocate floats!\n");
    }

    allocator_free(doubles);
    allocator_free(shorts);
    allocator_free(floats);

    printf("\nDone!\n");
    return 0;
}
