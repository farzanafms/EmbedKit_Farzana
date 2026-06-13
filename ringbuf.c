#include <stdio.h>
#include <stdint.h>

#define BUFFER_SIZE 8

typedef struct
{
    uint8_t buffer[8];
    uint8_t head;
    uint8_t tail;
    uint8_t count;
} RingBuffer;

void RB_Init(RingBuffer *rb)
{
    rb->head=0;
    rb->tail=0;
    rb->count=0;
}

int RB_IsFull(RingBuffer *rb)
{
    if(rb->count==BUFFER_SIZE)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

int RB_IsEmpty(RingBuffer *rb)
{
    if(rb->count==0)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

int RB_Write(RingBuffer *rb, uint8_t data)
{
    if(rb->count==BUFFER_SIZE)
    {
        return -1;
    }
    
    rb->buffer[rb->head] = data;

    rb->head = (rb->head + 1) % BUFFER_SIZE; 

    rb->count++;
    
    return 0;
}

int RB_Read(RingBuffer *rb, uint8_t *data)
{
    if(rb->count==0)
    {
        return -1;
    }
    
    *data = rb->buffer[rb->tail];

    rb->tail = (rb->tail + 1) % BUFFER_SIZE; 

    rb->count--;
    
    return 0;
}

uint8_t RB_Count(RingBuffer *rb)
{
    return rb->count;
}

int main()
{
    RingBuffer rb;
    uint8_t data;
    uint8_t write_data[] = {0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48};

    RB_Init(&rb);
    for(int i=0;i<8;i++)
    {
        RB_Write(&rb, write_data[i]);
        printf("Written: 0x%X Count: %d\n",write_data[i],RB_Count(&rb));
    }

    if(RB_IsFull(&rb))
    {
        printf("Buffer Full\n");
    }
    printf("Final Count = %d\n", RB_Count(&rb));
    
    if(RB_Write(&rb, 0x99)== -1)
    {
        printf("Write Failed (Buffer Full)\n");
    }

    for(int i = 0; i < 3; i++)
    {
        RB_Read(&rb, &data);
        printf("Read: 0x%X Count: %d\n", data, RB_Count(&rb));
    }

    uint8_t new_data[] = {0x49, 0x4A, 0x4B};
    for(int i = 0; i < 3; i++)
    {
        RB_Write(&rb, new_data[i]);
        printf("Written: 0x%X Count: %d\n", new_data[i], RB_Count(&rb));
    }

    while(!RB_IsEmpty(&rb))
    {
        RB_Read(&rb, &data);
        printf("Read: 0x%X Count: %d\n", data, RB_Count(&rb));
    }

    if(RB_Read(&rb, &data) == -1)
    {
        printf("Read Failed (Buffer Empty)\n");
    }
    return 0;
}