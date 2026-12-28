
#include <stdio.h>
#include <stdint.h>

#define BUFFER_SIZE 8U

typedef struct
{
    uint8_t data[BUFFER_SIZE];
    uint8_t head;
    uint8_t tail;
    uint8_t count;

} RingBuffer;

// Initialize buffer
void ringbuf_init(RingBuffer *rb)
{
    rb->head = 0U;
    rb->tail = 0U;
    rb->count = 0U;
}

// Check whether buffer is full
uint8_t ringbuf_is_full(const RingBuffer *rb)
{
    return (rb->count == BUFFER_SIZE);
}

// Check whether buffer is empty
uint8_t ringbuf_is_empty(const RingBuffer *rb)
{
    return (rb->count == 0U);
}

// Get number of stored bytes
uint8_t ringbuf_count(const RingBuffer *rb)
{
    return rb->count;
}

// Write one byte
uint8_t ringbuf_write(RingBuffer *rb, uint8_t value)
{
    if (ringbuf_is_full(rb))
    {
        return 0U;
    }

    rb->data[rb->head] = value;

    // Circular movement using bitwise AND
    rb->head = (uint8_t)(
        (rb->head + 1U) & (BUFFER_SIZE - 1U)
    );

    rb->count++;

    return 1U;
}

// Read one byte
uint8_t ringbuf_read(RingBuffer *rb, uint8_t *value)
{
    if (ringbuf_is_empty(rb))
    {
        return 0U;
    }

    *value = rb->data[rb->tail];

    // Circular movement using bitwise AND
    rb->tail = (uint8_t)(
        (rb->tail + 1U) & (BUFFER_SIZE - 1U)
    );

    rb->count--;

    return 1U;
}

// Main function
int main(void)
{
    RingBuffer rb;
    uint8_t value;
    uint32_t i;

    const uint8_t input_data[] =
    {
        0x41U, 0x42U, 0x43U, 0x44U,
        0x45U, 0x46U, 0x47U, 0x48U
    };

    // Step 1: Initialize
    ringbuf_init(&rb);

    printf("\n--- STEP 1: WRITE 8 BYTES ---\n");

    for (i = 0U; i < BUFFER_SIZE; i++)
    {
        if (ringbuf_write(&rb, input_data[i]))
        {
            printf("[WRITE] 0x%02X -> OK (count=%u)",
                   (unsigned int)input_data[i],
                   (unsigned int)ringbuf_count(&rb));

            if (ringbuf_is_full(&rb))
            {
                printf(" FULL");
            }

            printf("\n");
        }
    }

    // Step 2: Try writing when full
    printf("\n--- STEP 2: WRITE WHEN FULL ---\n");

    if (!ringbuf_write(&rb, 0x99U))
    {
        printf("[WRITE] 0x99 -> FAIL (buffer full)\n");
    }

    // Step 3: Read 3 bytes
    printf("\n--- STEP 3: READ 3 BYTES ---\n");

    for (i = 0U; i < 3U; i++)
    {
        if (ringbuf_read(&rb, &value))
        {
            printf("[READ] -> 0x%02X (count=%u)\n",
                   (unsigned int)value,
                   (unsigned int)ringbuf_count(&rb));
        }
    }

    // Step 4: Write 3 new bytes
    printf("\n--- STEP 4: WRITE 3 NEW BYTES ---\n");

    for (i = 0U; i < 3U; i++)
    {
        value = (uint8_t)(0x49U + i);

        if (ringbuf_write(&rb, value))
        {
            printf("[WRITE] 0x%02X -> OK (count=%u)\n",
                   (unsigned int)value,
                   (unsigned int)ringbuf_count(&rb));
        }
    }

    // Step 5: Read all remaining bytes
    printf("\n--- STEP 5: READ REMAINING BYTES ---\n");

    while (!ringbuf_is_empty(&rb))
    {
        if (ringbuf_read(&rb, &value))
        {
            printf("[READ] -> 0x%02X (count=%u)\n",
                   (unsigned int)value,
                   (unsigned int)ringbuf_count(&rb));
        }
    }

    // Step 6: Read when empty
    printf("\n--- STEP 6: READ WHEN EMPTY ---\n");

    if (!ringbuf_read(&rb, &value))
    {
        printf("[READ] (empty) -> FAIL (buffer empty)\n");
    }

    printf("\nFinal buffer count: %u\n",
           (unsigned int)ringbuf_count(&rb));

    return 0;
}
