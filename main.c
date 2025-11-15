#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define BAUD 9600
#define BUFFER 256

// Simulating Buffer
uint8_t uart_transmitter_buffer[BUFFER];
uint8_t uart_receiver_buffer[BUFFER];
int uart_transmitter_counter = 0;
int uart_receiver_counter = 0;

void transmitter(uint8_t data) {
  if (uart_transmitter_counter > BUFFER) {
    printf("Buffer Overflow Cik");
  }
  uart_transmitter_buffer[uart_transmitter_counter++] = data;
}

uint8_t receiver() {
  if (uart_receiver_counter == 0) {
    printf("Receiver Receive Empty Buffer");
    return 0xFF;
  }
  static int rx_index = 0; // <-- FIFO index
  uint8_t data = uart_receiver_buffer[rx_index++];
  uart_receiver_counter--;
  return data;
}

void byte_to_bits(uint8_t data, int bits[8]) {
    for (int i = 0; i < 8; i++) {
        bits[7 - i] = (data >> i) & 1; // MSB at index 0
    }
}

void draw_columns(int *bits, int count)
{
   // Row 1: #
    for (int i = 0; i < count; i++) {
        if (bits[i] == 1)
            putchar('#');
        else
            putchar(' ');
    }
    putchar('\n');

    // Row 2: *
    for (int i = 0; i < count; i++) {
        if (bits[i] == 0)
            putchar('*');
        else
            putchar(' ');
    }
    putchar('\n');}
void graphic(int bits[],int count){
  draw_columns(bits,count);
}
void simulate() {
    int bits[8];

    // Top row for all # bits
    for (int i = 0; i < uart_transmitter_counter; i++) {
        byte_to_bits(uart_transmitter_buffer[i], bits);
        for (int b = 0; b < 8; b++) {
            putchar(bits[b] ? '#' : ' ');
        }
    }
    putchar('\n');

    // Bottom row for all * bits
    for (int i = 0; i < uart_transmitter_counter; i++) {
        byte_to_bits(uart_transmitter_buffer[i], bits);
        for (int b = 0; b < 8; b++) {
            putchar(bits[b] ? ' ' : '*');
        }
    }
    putchar('\n');

    // Simulate moving data to receiver
    for (int i = 0; i < uart_transmitter_counter; i++) {
        uart_receiver_buffer[uart_receiver_counter++] = uart_transmitter_buffer[i];
    }

    uart_transmitter_counter = 0; // clear transmitter buffer
}

int main() {
  const char *message = "UART";

  for (int i = 0; i < strlen(message); i++) {
    transmitter(message[i]);
  }

  simulate();

  while (uart_receiver_counter > 0) {
    receiver();
  }
  return 0;
}
