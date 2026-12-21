//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "nessnd.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm1 *Form1;
//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TForm1::FormCreate(TObject *Sender)
{
Image1->Canvas->Brush->Color = clBlack;
TRect rect = Rect(0,0,Image1->Width,Image1->Height);
Image1->Canvas->FillRect(rect);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::StartBarChange(TObject *Sender)
{
TLabel *Labels[] = { Label7,Label8,Label9,Label10,Label11,Label12 };
TScrollBar *scrollbar = dynamic_cast<TScrollBar*>(Sender);
if (!scrollbar || scrollbar->Tag < 0 || scrollbar->Tag >= 6)
    return;
Labels[scrollbar->Tag]->Caption = IntToStr(scrollbar->Position);

TRect rect = Rect(0,0,Image1->Width,Image1->Height);
Image1->Canvas->FillRect(rect);
POINT StartPt;
POINT EndPt;
StartPt.x = 0;
StartPt.y = StartBar->Position << 3;
EndPt.x = (PeakBar->Position - StartBar->Position) * InTicksBar->Position;
EndPt.x /= 2;
EndPt.y = PeakBar->Position << 3;
Image1->Canvas->Pen->Color = clWhite;
Image1->Canvas->MoveTo(StartPt.x,StartPt.y ^ 127);
Image1->Canvas->LineTo(EndPt.x,EndPt.y ^ 127);
StartPt = EndPt;
EndPt.x = StartPt.x + (HoldBar->Position/2);
Image1->Canvas->MoveTo(StartPt.x,StartPt.y ^ 127);
Image1->Canvas->LineTo(EndPt.x,EndPt.y ^ 127);
StartPt = EndPt;
EndPt.x = StartPt.x + (((PeakBar->Position - EndBar->Position) * OutTicksBar->Position)/2);
EndPt.y = EndBar->Position << 3;
Image1->Canvas->MoveTo(StartPt.x,StartPt.y ^ 127);
Image1->Canvas->LineTo(EndPt.x,EndPt.y ^ 127);
Image1->Canvas->LineTo(384,EndPt.y ^ 127);

Edit1->Text = IntToHex(((InTicksBar->Position-1) << 4) | StartBar->Position,2) + " "
            + IntToHex(((OutTicksBar->Position-1) << 4) | PeakBar->Position,2) + " "
            + IntToHex(HoldBar->Position,2) + " "
            + IntToHex((RadioGroup1->ItemIndex << 6) | 0x30 | EndBar->Position,2);
}
//---------------------------------------------------------------------------



