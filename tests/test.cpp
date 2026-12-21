#include <cassert>
#include <iomanip>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

// Minimal VCL controls. Record the polyline instead of drawing to a window.
#define __fastcall
struct TObject { virtual ~TObject() = default; };
struct TScrollBar : TObject { int Tag, Position; };
struct TLabel { std::string Caption; };
struct TRect { int left, top, right, bottom; };
TRect Rect(int l, int t, int r, int b) { return {l, t, r, b}; }
struct POINT { int x, y; };
constexpr int clWhite = 0xffffff, clBlack = 0;
using Points = std::vector<std::pair<int, int>>;

struct Drawing {
    struct ColorRef { int Color = -1; } pen, brush;
    ColorRef *Pen = &pen, *Brush = &brush;
    Points points;
    void FillRect(TRect r) {
        assert(Brush->Color == clBlack && r.left == 0 && r.top == 0);
        assert(r.right == 384 && r.bottom == 128);
        points.clear();
    }
    void MoveTo(int x, int y) {
        if (points.empty()) points.emplace_back(x, y);
        else assert(points.back() == std::make_pair(x, y));
    }
    void LineTo(int x, int y) {
        assert(Pen->Color == clWhite);
        points.emplace_back(x, y);
    }
};

std::string IntToStr(int n) { return std::to_string(n); }
std::string IntToHex(int n, int width) {
    std::ostringstream out;
    out << std::hex << std::uppercase << std::setw(width) << std::setfill('0') << n;
    return out.str();
}

struct TForm1 {
    Drawing drawing;
    struct Image { int Width, Height; Drawing *Canvas; } image{384, 128, &drawing};
    Image *Image1 = &image;
    struct Edit { std::string Text; } edit;
    Edit *Edit1 = &edit;
    struct Radio { int ItemIndex; } radio{2};
    Radio *RadioGroup1 = &radio;
    TLabel labels[6];
    TLabel *Label7 = &labels[0], *Label8 = &labels[1], *Label9 = &labels[2],
           *Label10 = &labels[3], *Label11 = &labels[4], *Label12 = &labels[5];
    TScrollBar bars[6];
    TScrollBar *StartBar = &bars[0], *PeakBar = &bars[1], *EndBar = &bars[2],
               *HoldBar = &bars[3], *InTicksBar = &bars[4], *OutTicksBar = &bars[5];

    void FormCreate(TObject *);
    void StartBarChange(TObject *);
};

#include "../build/methods.inc"

int main() {
    TForm1 form{};
    form.FormCreate(nullptr);
    int values[] = {2, 12, 3, 15, 4, 5};
    for (int i = 0; i < 6; ++i) {
        form.bars[i].Tag = i;
        form.bars[i].Position = values[i];
    }
    for (int i = 0; i < 6; ++i) {
        form.StartBarChange(&form.bars[i]);
        assert(form.labels[i].Caption == std::to_string(values[i]));
        assert(form.edit.Text == "32 4C 0F B3");
        assert(form.drawing.points == Points({{0,111}, {20,31}, {27,31}, {49,103}, {384,103}}));
    }
    form.StartBar->Position = 0;
    form.PeakBar->Position = 15;
    form.EndBar->Position = 15;
    form.HoldBar->Position = 255;
    form.InTicksBar->Position = 1;
    form.OutTicksBar->Position = 16;
    form.radio.ItemIndex = 3;
    form.StartBarChange(form.HoldBar);
    assert(form.edit.Text == "00 FF FF FF");
    assert(form.drawing.points == Points({{0,127}, {7,7}, {134,7}, {134,7}, {384,7}}));

    // Miswired events must leave the previous envelope and labels alone.
    TObject sender;
    form.StartBar->Position = 8;
    form.StartBarChange(&sender);
    for (int tag : {-1, 6}) {
        form.StartBar->Tag = tag;
        form.StartBarChange(form.StartBar);
    }
    assert(form.edit.Text == "00 FF FF FF");
    assert(form.Label7->Caption == "2");
}
