
#include "lcd-test.h"

#define DEFAULT_FONT FONT_arial_20X23

char str[32];

static uint32_t draw_time=0;
static void clearTime(void){
  draw_time=HAL_GetTick();
}
static void printTime(void){
  char str[8];
  uint8_t t = UG_FontGetTransparency();
  sprintf(str,"%lums",HAL_GetTick()-draw_time);
  UG_FontSelect(DEFAULT_FONT);
  UG_SetForecolor(C_YELLOW);
  UG_SetBackcolor(C_BLACK);
  UG_FontSetTransparency(0);
  UG_PutString(10, 15, str);
  UG_FontSetTransparency(t);
  UG_Update();
}
/**
 * @brief A Simple test function for ST7735
 * @param  none
 * @return  none
 */

static void window_1_callback(UG_MESSAGE *msg);

#define MAX_OBJECTS 10

static UG_WINDOW window_1;
static UG_BUTTON button_1;
static UG_TEXTBOX textbox_1;
static UG_OBJECT obj_buff_wnd_1[MAX_OBJECTS];
static UG_PROGRESS pgb;
void LCD_Test(void)
{

  int16_t x=40,y=40,rad=20,count=0;
  int8_t xadd=2,yadd=2,dstep=2;
  uint8_t r=0,g=0,b=0, t;
  uint32_t start, show;

  UG_FontSetTransparency(1);

  UG_FillScreen(C_BLACK);

  LCD_PutStr(50, 56, "STARTING TEST", DEFAULT_FONT, C_GREEN, C_BLACK);
  HAL_Delay(500);

  UG_FillScreen(C_BLACK);
  show=start=HAL_GetTick();
  t = UG_FontGetTransparency();
  while(HAL_GetTick()-start<4000){
    UG_FillFrame(x-rad, y-rad, x+rad, y+rad, C_BLACK);
    x+=xadd;
    y+=yadd;
    if(x-rad<1){
      xadd=dstep;
      x+=xadd;
    }
    else if(x+rad>(LCD_WIDTH-1)){
      xadd=-dstep;
      x+=xadd;
    }

    if(y-rad<1){
      yadd=dstep;
      y+=yadd;
    }
    else if(y+rad>(LCD_HEIGHT-1)){
      yadd=-dstep;
      y+=yadd;
    }

    UG_FillCircle(x, y, rad, C_WHITE);
    UG_FontSetTransparency(0);
    LCD_PutStr(0, 0, str, DEFAULT_FONT, C_RED, C_BLACK);
    UG_FontSetTransparency(t);
    UG_Update();
    count++;
    if(HAL_GetTick()-show>999){
      show=HAL_GetTick();
      sprintf(str,"%dFPS",count);
      count=0;
    }
  }

  for(r=0; r<32;r++){                                       // R++, G=0, B=0
    UG_FillScreen((uint16_t)r<<11 | g<<5 | b);
    UG_Update();
  }
  r=31;
  for(g=0; g<64;g+=2){                                      // R=31, G++, B=0
    UG_FillScreen((uint16_t)r<<11 | g<<5 | b);
    UG_Update();
  }
  g=63;
  for(r=28; r;r--){                                         // R--, Gmax, B=0
    UG_FillScreen((uint16_t)r<<11 | g<<5 | b);
    UG_Update();
  }
  for(b=0; b<32;b++){                                       // R=0, Gmax, B++
    UG_FillScreen((uint16_t)r<<11 | g<<5 | b);
    UG_Update();
  }
  b=31;
  for(g=56; g;g-=2){                                        // R=0, G--, Bmax
    UG_FillScreen((uint16_t)r<<11 | g<<5 | b);
    UG_Update();
  }
  for(r=0; r<32;r++){                                       // R++, G=0, Bmax
    UG_FillScreen((uint16_t)r<<11 | g<<5 | b);
    UG_Update();
  }
  r=31;
  for(g=0; g<64;g+=2){                                      // Rmax, G++, Bmax
    UG_FillScreen((uint16_t)r<<11 | g<<5 | b);
    UG_Update();
  }


  UG_FillScreen(C_RED);
  UG_Update();
  HAL_Delay(500);
  UG_FillScreen(C_GREEN);
  UG_Update();
  HAL_Delay(500);
  UG_FillScreen(C_BLUE);
  UG_Update();
  HAL_Delay(500);
  UG_FillScreen(C_BLACK);
  UG_Update();
  HAL_Delay(500);

  clearTime();
  UG_FillScreen(C_WHITE);
  printTime();
  LCD_PutStr(10, 5, "Fill", DEFAULT_FONT, C_RED, C_WHITE);
  UG_Update();
  HAL_Delay(1000);

  UG_FillScreen(C_BLACK);
  LCD_PutStr(10, 5, "Font", DEFAULT_FONT, C_RED, C_BLACK);
  clearTime();
  LCD_PutStr(10, 35, "Hello Steve!", DEFAULT_FONT, C_CYAN, C_BLACK);
  LCD_PutStr(10, 55, "Hello Steve!", DEFAULT_FONT, C_ORANGE_RED, C_BLACK);
  LCD_PutStr(10, 75, "Hello Steve!", DEFAULT_FONT, C_LIME_GREEN, C_BLACK);
  LCD_PutStr(10, 95, "Hello Steve!", DEFAULT_FONT, C_HOT_PINK, C_BLACK);
  UG_Update();
  printTime();
  HAL_Delay(1000);

#if DEMO_FLASH_KB >=128
  UG_FillScreen(C_BLACK);
  LCD_PutStr(10, 5, "Big font", DEFAULT_FONT, C_RED, C_BLACK);
  clearTime();
  LCD_PutStr(10, 35, "Hello", FONT_arial_49X57, C_CYAN, C_BLACK);
  LCD_PutStr(10, 80, "Steve!", FONT_arial_49X57, C_CYAN, C_BLACK);
  UG_Update();
  printTime();
  HAL_Delay(1000);
#endif

  UG_FillScreen(C_RED);
  LCD_PutStr(10, 5, "Line", DEFAULT_FONT, C_YELLOW, C_RED);
  clearTime();
  UG_DrawLine(10, 30, 10, 100, C_WHITE);
  UG_DrawLine(10, 30, 100, 30, C_WHITE);
  UG_DrawLine(10, 30, 100, 100, C_WHITE);
  UG_Update();
  printTime();
  HAL_Delay(1000);

  UG_FillScreen(C_RED);
  LCD_PutStr(10, 5, "Rect", DEFAULT_FONT, C_YELLOW, C_RED);
  clearTime();
  UG_DrawFrame(10, 30, 100, 100, C_WHITE);
  UG_Update();
  printTime();
  HAL_Delay(1000);

  UG_FillScreen(C_RED);
  LCD_PutStr(10, 5, "Filled Rect", DEFAULT_FONT, C_YELLOW, C_RED);
  clearTime();
  UG_FillFrame(10, 30, 100, 100, C_WHITE);
  UG_Update();
  printTime();
  HAL_Delay(1000);

  UG_FillScreen(C_RED);
  LCD_PutStr(10, 5, "Mesh.", DEFAULT_FONT, C_YELLOW, C_RED);
  clearTime();
  UG_DrawMesh(10, 30, 100, 100, 5, C_WHITE);
  UG_Update();
  printTime();
  HAL_Delay(1000);

  UG_FillScreen(C_RED);
  LCD_PutStr(10, 5, "Circle", DEFAULT_FONT, C_YELLOW, C_RED);
  clearTime();
  UG_DrawCircle(45, 65, 30, C_WHITE);
  UG_Update();
  printTime();
  HAL_Delay(1000);

  UG_FillScreen(C_RED);
  LCD_PutStr(10, 5, "Filled Circle", DEFAULT_FONT, C_YELLOW, C_RED);
  UG_Update();
  clearTime();
  UG_FillCircle(45, 65, 30, C_WHITE);
  UG_Update();
  printTime();
  HAL_Delay(1000);

  UG_FillScreen(C_RED);
  LCD_PutStr(10, 5, "Triangle", DEFAULT_FONT, C_YELLOW, C_RED);
  clearTime();
  UG_DrawTriangle(10, 30, 100, 30, 50, 100, C_WHITE);
  UG_Update();
  printTime();
  HAL_Delay(1000);

  UG_FillScreen(C_RED);
  clearTime();
  LCD_PutStr(10, 5, "Filled Tri.", DEFAULT_FONT, C_YELLOW, C_RED);
  UG_FillTriangle(10, 30, 100, 30, 50, 100, C_WHITE);
  UG_Update();
  printTime();
  HAL_Delay(1000);

  clearTime();
  // Create the window
  UG_WindowCreate(&window_1, obj_buff_wnd_1, MAX_OBJECTS, window_1_callback);
  // Window Title
  UG_WindowSetTitleText(&window_1, "Test Window");
  UG_WindowSetTitleTextFont(&window_1, DEFAULT_FONT);
  UG_WindowSetTitleHeight(&window_1, 15);
  UG_WindowSetXStart(&window_1, 0);
  UG_WindowSetYStart(&window_1, 0);
  UG_WindowSetXEnd(&window_1, LCD_WIDTH-1);
  UG_WindowSetYEnd(&window_1, LCD_HEIGHT-1);

  // Create Buttons
  UG_ButtonCreate(&window_1, &button_1, BTN_ID_0, 5, 5, 70, 35);
  //Label Buttons
  UG_ButtonSetFont(&window_1,BTN_ID_0,DEFAULT_FONT);
  UG_ButtonSetForeColor(&window_1,BTN_ID_0, C_BLACK);
  UG_ButtonSetBackColor(&window_1, BTN_ID_0, C_LIGHT_GRAY);
  UG_ButtonSetText(&window_1,BTN_ID_0,"3D Btn");

  // Create Textbox
  UG_TextboxCreate(&window_1, &textbox_1, TXB_ID_0, 10, 40, LCD_WIDTH-20, 65);
  UG_TextboxSetFont(&window_1, TXB_ID_0, DEFAULT_FONT);
  UG_TextboxSetText(&window_1, TXB_ID_0, "Some Text");
  UG_TextboxSetBackColor(&window_1, TXB_ID_0, C_LIGHT_YELLOW);
  UG_TextboxSetForeColor(&window_1, TXB_ID_0, C_BLACK);
  UG_TextboxSetAlignment(&window_1, TXB_ID_0, ALIGN_CENTER);

  // Create progress bar
  UG_ProgressCreate(&window_1, &pgb, PGB_ID_0, 10, 72, LCD_WIDTH-20, 85);
  UG_ProgressSetForeColor(&window_1, PGB_ID_0, C_ROYAL_BLUE);

  UG_WindowShow(&window_1);
  UG_Update();
  printTime();
  HAL_Delay(1000);
  uint32_t btn_time,progress_time,now;
  uint8_t i=0, j=0,u=0;
  btn_time = progress_time = HAL_GetTick();
  while(1){
    now=HAL_GetTick();
    if(now-btn_time>199){
      btn_time=now;
      u=1;
      i++;
      UG_TouchUpdate((i&1 ? 10 : -1), (i&1 ? 31 : -1), OBJ_TOUCH_STATE_CHANGED | (i&1 ? OBJ_TOUCH_STATE_IS_PRESSED : 0));
      if(i==9){
        UG_ButtonSetText(&window_1,BTN_ID_0,"2D Btn");
        UG_ButtonSetStyle(&window_1, BTN_ID_0, BTN_STYLE_2D);
      }
      if(i>19){
        break;
      }
    }
    if(now-progress_time>19){
      progress_time=now;
      u=1;
      if(++j>100)
        j=0;
      UG_ProgressSetProgress(&window_1, PGB_ID_0, j);
    }
    if(u){
      u=0;
      UG_Update();
    }
  }
  UG_WindowHide(&window_1);
  UG_WindowDelete(&window_1);
  UG_Update();
  t = UG_FontGetTransparency();
#if DEMO_FLASH_KB >=64
  UG_FillScreen(0x4b10);
  clearTime();
  UG_DrawBMP((LCD_WIDTH-fry.width)/2, (LCD_HEIGHT-fry.height)/2, &fry);
  UG_Update();
  printTime();
  UG_FontSetTransparency(0);
  LCD_PutStr(10, 5, "Image", DEFAULT_FONT, C_YELLOW, C_RED);
  UG_Update();
  UG_FontSetTransparency(t);
#endif
  HAL_Delay(1000);
}


static void window_1_callback(UG_MESSAGE *msg)
{
/*
    if(msg->type == MSG_TYPE_OBJECT)
    {
        if(msg->id == OBJ_TYPE_BUTTON)
        {
            if(msg->event == OBJ_EVENT_PRESSED)
            {
                switch(msg->sub_id)
                {
                    case BTN_ID_0:
                    {
                        LED4_Write(0);
                        UG_ButtonHide(&window_1,BTN_ID_1);
                        break;
                    }
                    case BTN_ID_1:
                    {
                        UG_TextboxSetText(&window_1, TXB_ID_0, "Pressed!");
                        break;
                    }
                    case BTN_ID_2:
                    {
                        LED4_Write(1);
                        UG_ButtonShow(&window_1,BTN_ID_1);
                        break;
                    }
                    case BTN_ID_3:
                    {
                        UG_TextboxSetText(&window_1, TXB_ID_0, "Pressed!");
                        LED4_Write(!LED4_Read());
                        break;
                    }
                }
            }
            if(msg->event == OBJ_EVENT_RELEASED)
            {
                if(msg->sub_id == BTN_ID_1)
                {
                        UG_TextboxSetText(&window_1, TXB_ID_0, "This is a \n test sample window!");
                }
                if(msg->sub_id == BTN_ID_3)
                {
                        UG_TextboxSetText(&window_1, TXB_ID_0, "This is a \n test sample window!");
                }
            }
        }
    }
*/
}
