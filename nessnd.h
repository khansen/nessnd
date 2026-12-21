//---------------------------------------------------------------------------
#ifndef nessndH
#define nessndH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TForm1 : public TForm
{
__published:	// IDE-managed Components
    TScrollBar *StartBar;
    TLabel *Label1;
    TScrollBar *PeakBar;
    TLabel *Label2;
    TScrollBar *EndBar;
    TLabel *Label3;
    TScrollBar *HoldBar;
    TLabel *Label4;
    TScrollBar *InTicksBar;
    TLabel *Label5;
    TLabel *Label6;
    TScrollBar *OutTicksBar;
    TImage *Image1;
    TLabel *Label7;
    TLabel *Label8;
    TLabel *Label9;
    TLabel *Label10;
    TLabel *Label11;
    TLabel *Label12;
    TRadioGroup *RadioGroup1;
    TEdit *Edit1;
    TLabel *Label13;
    TLabel *Label14;
    TLabel *Label15;
    TLabel *Label16;
    TLabel *Label17;
    void __fastcall FormCreate(TObject *Sender);
    void __fastcall StartBarChange(TObject *Sender);
    
    
private:	// User declarations
public:		// User declarations
    __fastcall TForm1(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TForm1 *Form1;
//---------------------------------------------------------------------------
#endif
