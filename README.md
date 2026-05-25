# Image Steganography Using C

A secure and efficient command-line based Image Steganography project developed in C for hiding and extracting secret messages inside BMP image files using Least Significant Bit (LSB) encoding technique.

---

# Overview

Steganography is the practice of concealing secret information within another medium such that the existence of the hidden data remains unnoticed.

This project implements:

* Message Encoding
* Message Decoding
* Password/Secret Data Protection
* BMP Image Processing
* Bit Manipulation Techniques

The application hides confidential text data inside a bitmap image without visibly altering the image quality.

---

# Features

## Encoding

* Hide secret text inside BMP images
* Preserve image quality
* Store metadata for decoding

## Decoding

* Extract hidden messages from encoded images
* Recover original secret data accurately

## Security

* Uses LSB (Least Significant Bit) encoding
* Prevents visible distortion in images

## File Handling

* Reads and writes BMP image files
* Supports secret text file processing

---

# Concepts Used

* File Handling
* Bitwise Operations
* Image Processing
* Command-Line Arguments
* Structures
* Modular Programming
* Data Encoding Techniques

---

# Working Principle

The project uses the **Least Significant Bit (LSB)** method.

### Encoding Process

* Read source BMP image
* Read secret message
* Replace least significant bits of image bytes with secret message bits
* Generate encoded image

### Decoding Process

* Read encoded image
* Extract hidden bits
* Reconstruct original secret message

---

# Project Structure

```text id="ljjlwm"
├── encode.c
├── decode.c
├── common.h
├── encode.h
├── decode.h
├── types.h
├── main.c
├── secret.txt
├── beautiful.bmp
└── stego.bmp
```

---

# Module Description

## main.c

* Handles program execution
* Parses command-line arguments
* Calls encode/decode modules

---

## encode.c

Implements:

* Image encoding logic
* LSB insertion
* Secret data embedding

---

## decode.c

Implements:

* Secret message extraction
* Decoding logic
* Data reconstruction

---

## common.h

Contains:

* Common macros
* Shared declarations
* Utility definitions

---

## encode.h / decode.h

Contains:

* Structure definitions
* Function declarations

---

# Technologies Used

* C Programming Language
* GCC Compiler
* Standard C Libraries
* BMP File Format

---

# Requirements

* Linux Operating System
* GCC Compiler
* BMP Image File

---

# Compilation

Compile the project using:

```bash id="h3o2d9"
gcc *.c -o steganography
```

---

# Usage

## Encoding

```bash id="c1lksq"
./steganography -e beautiful.bmp secret.txt stego.bmp
```

### Parameters

* `-e` → Encode operation
* `beautiful.bmp` → Source image
* `secret.txt` → File containing secret message
* `stego.bmp` → Output encoded image

---

## Decoding

```bash id="x2q1nh"
./steganography -d stego.bmp output.txt
```

### Parameters

* `-d` → Decode operation
* `stego.bmp` → Encoded image
* `output.txt` → Extracted secret message

---

# Sample Workflow

## Encoding

1. Select source BMP image
2. Provide secret text file
3. Generate stego image

## Decoding

1. Provide encoded image
2. Extract hidden message
3. Recover original data

---

# Advantages

* Simple and efficient implementation
* Minimal image distortion
* Secure hidden communication
* Lightweight project structure

---

# Future Enhancements

* AES encryption support
* Password-protected decoding
* Support for PNG/JPEG formats
* GUI-based application
* Audio and video steganography
* Multi-file embedding

---

# Learning Outcomes

This project helps in understanding:

* Steganography concepts
* Image processing fundamentals
* Bit manipulation techniques
* File handling in C
* Modular software development

---

# Author

**Ramanesh M**

---
