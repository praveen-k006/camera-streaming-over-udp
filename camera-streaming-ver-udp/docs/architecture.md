# Architecture

The project follows a producer-consumer model.

## Sender

Camera API

↓

Frame Copy

↓

Frame Queue

↓

Worker Thread

↓

UDP Packetization

↓

Network

## Receiver

UDP Socket

↓

Packet Reassembly

↓

Frame Buffer

↓

OpenCV Display
