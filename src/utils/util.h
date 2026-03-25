#pragma once
#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>
#include <iostream>

/* unsinged */
#define usize size_t 
#define u8    uint8_t 
#define u16   uint16_t 
#define u32   uint32_t 
#define u64   uint64_t
#define uint  unsigned int 

/* singed */
#define i8    int8_t
#define i16   int16_t 
#define i32   int32_t
#define i64   int64_t 

#define f64   double

//
// file
// 
bool read_file(const std::string filename, std::string* source);

