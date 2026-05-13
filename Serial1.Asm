T2CON           EQU     0C8H
RCAP2L          EQU     0CAH 
RCAP2H          EQU     0CBH 

DBufffer_4Byte  EQU     30H     

Count_D22_L     EQU     34H
Count_D22_H     EQU     35H
Count_D23_L     EQU     36H
Count_D23_H     EQU     37H

PortO_LEDGreen  EQU     P3.7    

Pin_D22         EQU     P1.0
Pin_D23         EQU     P1.1

        ORG     0000H   
        JMP     0100H

        ORG     0100H
        MOV     SP,#3FH
        
        SETB    Pin_D22
        SETB    Pin_D23
        
        MOV     Count_D22_L, #0
        MOV     Count_D22_H, #0
        MOV     Count_D23_L, #0
        MOV     Count_D23_H, #0

        CLR     EA      
        CALL    Delay_250M      
        CALL    Initial_Serial  
        CALL    Send_ClrScr     
        
        CALL    Display_Data    ; ????? 0000 ???????????????

Main_Loop:      
        ; --- ??????????? D22 ---
        JB      Pin_D22, Check_D23  
Wait_D22_High:  
        JNB     Pin_D22, Wait_D22_High 
        INC     Count_D22_L
        MOV     A, Count_D22_L
        JNZ     Print_D22
        INC     Count_D22_H
Print_D22:
        CALL    Display_Data
        CPL     PortO_LEDGreen
        JMP     Main_Loop

Check_D23:
        ; --- ??????????? D23 ---
        JB      Pin_D23, Main_Loop
Wait_D23_High:  
        JNB     Pin_D23, Wait_D23_High
        INC     Count_D23_L
        MOV     A, Count_D23_L
        JNZ     Print_D23
        INC     Count_D23_H
Print_D23:
        CALL    Display_Data
        CPL     PortO_LEDGreen
        JMP     Main_Loop

; ???????????????????
Display_Data:
        MOV     DPTR, #Header_D22  
        CALL    Send_Table
        MOV     A, Count_D22_H
        CALL    Send_2HEX
        MOV     A, Count_D22_L
        CALL    Send_2HEX
        CALL    Send_LineFeed
        
        MOV     DPTR, #Header_D23  
        CALL    Send_Table
        MOV     A, Count_D23_H
        CALL    Send_2HEX
        MOV     A, Count_D23_L
        CALL    Send_2HEX
        CALL    Send_LineFeed
        RET

$INCLUDE (myDelay.A51)
$INCLUDE (mySerial1.A51)
$INCLUDE (myHex2BCD.A51)

Header_D22:     DB      'D22 Count = ',00
Header_D23:     DB      'D23 Count = ',00
        
        END