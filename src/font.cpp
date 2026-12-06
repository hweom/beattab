#include "fretmenot/font.hpp"
#include <algorithm>
#include <iterator>
namespace bt {
namespace {
#include "font_data.inc"
}
const FontGlyph& fontGlyph(uint32_t cp,int size) {
    auto& glyphs=fontGlyphs[std::clamp(size,1,4)-1];
    auto it=std::lower_bound(std::begin(glyphs),std::end(glyphs),cp,[](const FontGlyph& g,uint32_t c){return g.codepoint<c;});
    return it!=std::end(glyphs) && it->codepoint==cp?*it:glyphs['?'-32];
}
bool fontPixel(const FontGlyph& g,int x,int y) {auto bit=y*g.width+x;return fontBits[g.offset+bit/8] & (1u<<(bit%8));}
uint32_t nextCodepoint(const std::string& s,size_t& i) {
    auto first=static_cast<unsigned char>(s[i++]);if(first<128)return first;
    int count=first>=0xc2 && first<=0xdf?1:first>=0xe0 && first<=0xef?2:first>=0xf0 && first<=0xf4?3:0;
    if(!count || i+count>s.size())return '?';
    uint32_t cp=first & ((1u<<(6-count))-1);
    for(int j=0;j<count;++j) {auto v=static_cast<unsigned char>(s[i+j]);if((v&0xc0)!=0x80)return '?';cp=(cp<<6)|(v&63);}
    if(cp<(count==1?0x80u:count==2?0x800u:0x10000u) || cp>0x10ffff || (cp>=0xd800 && cp<=0xdfff))return '?';
    i+=count;return cp;
}
int textWidth(const std::string& s,int size) {int width=0;for(size_t i=0;i<s.size();)width+=fontGlyph(nextCodepoint(s,i),size).advance;return width;}
size_t textPrefix(const std::string& s,int width,int size) {
    int used=0;size_t i=0;
    while(i<s.size()) {auto start=i;used+=fontGlyph(nextCodepoint(s,i),size).advance;if(used>width)return start;}
    return s.size();
}
}
