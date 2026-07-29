# Camera Streaming over UDP using QNX SDP 8.0

A client-server application developed as part of a capstone project to transmit live camera frames from a Raspberry Pi 4 running QNX SDP 8.0 to a Windows receiver over UDP.

The sender captures camera frames using the QNX Camera API, fragments each frame into UDP packets, and transmits them across the network. The receiver reconstructs the frame and displays it using OpenCV.

## Features

- Camera capture using the QNX Camera API
- Multithreaded producer-consumer architecture
- Frame queue for asynchronous processing
- UDP packet fragmentation and reassembly
- OpenCV-based receiver
- Frame numbering and packet sequencing

## Repository Structure

```
.
├── sender/
│   ├── src/
│   ├── Makefile
│   └── common.mk
├── receiver/
│   └── Receiver.cpp
├── docs/
└── README.md
```

## System Architecture

```
Camera
   │
   ▼
QNX Camera API
   │
   ▼
Frame Queue
   │
   ▼
Worker Thread
   │
   ▼
UDP Sender
~~~~~~~~~~~~~~~~~~~~~~ Network ~~~~~~~~~~~~~~~~~~~~~~
UDP Receiver
   │
   ▼
Frame Reconstruction
   │
   ▼
OpenCV Display
```

## Packet Format

Each UDP packet contains a small header followed by image data.

```c
typedef struct
{
    uint32_t frameNumber;
    uint16_t packetNumber;
    uint16_t totalPackets;
    uint16_t payloadSize;
} PacketHeader;
```

## Technologies

- QNX SDP 8.0
- Raspberry Pi 4
- C
- C++
- POSIX Threads
- UDP Sockets
- OpenCV 4.x

## Build

### Sender

Import the Momentics project and build for the Raspberry Pi target.

### Receiver

```
g++ Receiver.cpp -o Receiver.exe \
    $(pkg-config --cflags --libs opencv4) \
    -lws2_32
```

## Known Limitation

During testing, the application successfully transmitted and reconstructed image frames over UDP. Investigation showed that the camera subsystem was configured for the Raspberry Pi Camera Module 3 (IMX708), while testing was performed using a generic USB UVC webcam. The transmitted frames contained a test pattern rather than live image data, indicating that the limitation originated in the camera subsystem configuration or available camera driver support rather than the streaming application itself.

## Future Improvements

- Support additional camera drivers
- RTP/RTSP streaming
- H.264 compression
- Packet loss recovery
- Adaptive bitrate
- Cross-platform sender

## Author

Praveen
