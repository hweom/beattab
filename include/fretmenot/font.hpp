#pragma once
#include <cstdint>
#include <string>
namespace bt {
struct FontGlyph {uint32_t codepoint,offset;int16_t x,y;uint16_t width,height,advance;};
const FontGlyph& fontGlyph(uint32_t codepoint,int size);
bool fontPixel(const FontGlyph& glyph,int x,int y);
uint32_t nextCodepoint(const std::string& text,size_t& offset);
int textWidth(const std::string& text,int size);
size_t textPrefix(const std::string& text,int width,int size);
}
