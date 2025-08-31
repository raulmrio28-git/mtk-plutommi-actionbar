/*
** ===========================================================================
**
** File: 
**     ActionBar.c
**
** Description: 
**     Mateiral ActionBar
** 
** History: 
**
** when          who             what, where, why
** ----------    ------------    --------------------------------
** 2025/08/25	 konakona        Created.
**
** ===========================================================================
*/

/* 
**----------------------------------------------------------------------------
**  Includes
**---------------------------------------------------------------------------- 
*/

#include "ActionBar.h"
#include "MMI_features.h"
#include "GlobalResDef.h"
#include "wgui_draw_manager.h"
#include "gui.h"
#include "gdi_include.h"
#include "gui_themes.h"
#include "gui_theme_struct.h"
#include "gui_config.h"
#include "gui_typedef.h"
#include "gui_switch.h"
#include "wgui.h"
#include "wgui_include.h"
#include "wgui_categories_util.h"
#include "IdleObject.h"
#include "mmi_rp_app_fwh_actionbar_def.h"
#include "ModeSwitchSrvGprot.h"
#include "FlightModeGprot.h"
#include "BtcmSrvGprot.h"
#include "ProfilesSrv.h"
#include "mmi_rp_app_profiles_def.h"
#include "SimCtrlSrvGprot.h"
#include "mmi_rp_app_mode_switch_def.h"
#include "mmi_rp_srv_flight_mode_def.h"
#include "BTMMIScr.h"
#include "AlertScreen.h"
#include "ScrLockerGprot.h"
#include "ShutdownSrvGprot.h"

/*
**----------------------------------------------------------------------------
**  Definitions
**----------------------------------------------------------------------------
*/

#define ACTIONBAR_ITEM_PER_ROW		2
#define ACTIONBAR_ITEM_HEIGHT		32
#define ACTIONBAR_TEXT_SIZE			MMI_small_font
#define	ACTIONBAR_ICON_SIZE			ACTIONBAR_ITEM_HEIGHT
#define ACTIONBAR_ITEMS				(sizeof(fwh_actionbar_items_arr)/sizeof(fwh_actionbar_item))

enum {
	ACTIONBAR_OFF = 0,
	ACTIONBAR_ON = 1,
	ACTIONBAR_NOVALUE = 2,
	ACTIONBAR_UNAVAILABLE = 0x100,
	ACTIONBAR_DISABLE = 0x1000
};

void fwh_actionbar_exit(void);

/*
**----------------------------------------------------------------------------
**  Type Definitions
**----------------------------------------------------------------------------
*/

fwh_actionbar_item fwh_actionbar_items_arr[] = {
	{AB_ITEM_LOCK, STR_FWH_ACTIONBAR_LOCK, IMG_ID_FWH_ACTIONBAR_LOCK},
	{AB_ITEM_POWER, STR_FWH_ACTIONBAR_POWER, IMG_ID_FWH_ACTIONBAR_PWR},
#if (MMI_MAX_SIM_NUM >= 2)
	{AB_ITEM_SIMCARD_1, STR_FWH_ACTIONBAR_SIM1, IMG_ID_FWH_ACTIONBAR_SIM1},
	{AB_ITEM_SIMCARD_2, STR_FWH_ACTIONBAR_SIM2, IMG_ID_FWH_ACTIONBAR_SIM2},
#endif
	{AB_ITEM_FLIGHT, STR_FWH_ACTIONBAR_FLIGHT, IMG_ID_FWH_ACTIONBAR_FLIGHT},
#ifdef __MMI_BT_SUPPORT__
	{AB_ITEM_BT, STR_FWH_ACTIONBAR_BT, IMG_ID_FWH_ACTIONBAR_BT},
#endif
	{AB_ITEM_PROFILE, STR_FWH_ACTIONBAR_PROFILE, 0},
#ifdef __FWH_FEATURE_TORCH__ 
	{AB_ITEM_TORCH, STR_FWH_ACTIONBAR_TORCH, IMG_ID_FWH_ACTIONBAR_TORCH}, 
#endif
};

/*
**----------------------------------------------------------------------------
**  Global variables
**----------------------------------------------------------------------------
*/

/*
**----------------------------------------------------------------------------
**  Internal variables
**----------------------------------------------------------------------------
*/

static kal_bool fwh_actionbar_is_display_up;
static S32 fwh_actionbar_sel_item;
static scrolling_text fwh_actionbar_scrooling_text;
static kal_bool fwh_actionbar_sel_item_is_Scrooling = KAL_FALSE;

extern void fwh_modeswitch_do_switchmode(U32 item);
extern void mmi_profiles_entry_main_screen(void);
extern void fwh_idle_switch_torch(void);

#ifdef __FWH_FEATURE_TORCH__
extern kal_bool fwh_custom_toch_enable;
#endif

/*
**----------------------------------------------------------------------------
**  Function(internal use only) Declarations
**----------------------------------------------------------------------------
*/

static void fwh_actionbar_get_goback_icon_dim(S32* w, S32* h)
{
	S32 tw, th;

	gui_measure_image(GetImage(IMG_ID_FWH_ACTIONBAR_BACK), &tw, &th);

	if (w)
		*w = tw;
	if (h)
		*h = th;
}

static void fwh_actionbar_draw_goback_icon()
{
	S32 w, h;
	S32 x, y;
	fwh_actionbar_get_goback_icon_dim(&w, &h);
	x = ((GDI_LCD_WIDTH-w)>>1)-1;
	y = (GDI_LCD_HEIGHT-MMI_SOFTKEY_BAR_HEIGHT)+(MMI_SOFTKEY_BAR_HEIGHT-h);

	setSoftkeyTargetLayer(MMI_FALSE);
	gdi_layer_push_and_set_clip(x,y,x+w,y+h);
	gui_draw_filled_area(0,(GDI_LCD_HEIGHT-MMI_SOFTKEY_BAR_HEIGHT)-1, 
						 GDI_LCD_WIDTH-1, GDI_LCD_HEIGHT-1,
						 current_MMI_theme->softkey_bar_bkg_filler);
	
	if (fwh_actionbar_is_display_up == KAL_TRUE)
		gdi_image_draw_blend2layers(x,y,GetImage(IMG_ID_FWH_ACTIONBAR_BACK));
	gdi_layer_pop_clip();
	restoreSoftkeyTargetLayer();
	gui_BLT_double_buffer(x, y, x+w, y+h);
}

#if (MMI_MAX_SIM_NUM >= 2)
static void fwh_actionbar_set_sim1(void)
{
	srv_mode_switch_type_enum type = srv_mode_switch_get_current_mode();
	kal_bool is_sim1 = (type&SRV_MODE_SWITCH_SIM1) != 0;
	if (is_sim1 == KAL_FALSE)
	{
		switch (type)
		{
			case SRV_MODE_SWITCH_ALL_OFF:
				fwh_modeswitch_do_switchmode(MENU_ID_MODE_SWITCH_CARD1);
				break;
			case SRV_MODE_SWITCH_SIM2:
				fwh_modeswitch_do_switchmode(MENU_ID_MODE_SWITCH_DUALCARD);
				break;			
		}
	}
	else
	{
		switch (type)
		{
			case SRV_MODE_SWITCH_SIM1:
				fwh_modeswitch_do_switchmode(MENU_ID_MODE_SWITCH_FLIGHTMODE);
				break;
			case SRV_MODE_SWITCH_SIM_ALL:
				fwh_modeswitch_do_switchmode(srv_mode_switch_get_current_mode() & SRV_MODE_SWITCH_SIM2 ? MENU_ID_MODE_SWITCH_CARD2 : MENU_ID_MODE_SWITCH_FLIGHTMODE);
				break;
		}		
	}
	mmi_popup_display_simple((WCHAR *)get_string(STR_GLOBAL_DONE), MMI_EVENT_SUCCESS, GRP_ID_ROOT, 0);
}

static void fwh_actionbar_set_sim2(void)
{
	srv_mode_switch_type_enum type = srv_mode_switch_get_current_mode();
	kal_bool is_sim2 = (type&SRV_MODE_SWITCH_SIM2) != 0;

	if (is_sim2 == KAL_FALSE)
	{
		switch (type)
		{
			case SRV_MODE_SWITCH_ALL_OFF:
				fwh_modeswitch_do_switchmode(MENU_ID_MODE_SWITCH_CARD2);
				break;
			case SRV_MODE_SWITCH_SIM1:
				fwh_modeswitch_do_switchmode(MENU_ID_MODE_SWITCH_DUALCARD);
				break;			
		}
	}
	else
	{
		switch (type)
		{
			case SRV_MODE_SWITCH_SIM2:
				fwh_modeswitch_do_switchmode(MENU_ID_MODE_SWITCH_FLIGHTMODE);
				break;
			case SRV_MODE_SWITCH_SIM_ALL:
				fwh_modeswitch_do_switchmode(srv_mode_switch_get_current_mode() & SRV_MODE_SWITCH_SIM1 ? MENU_ID_MODE_SWITCH_CARD1 : MENU_ID_MODE_SWITCH_FLIGHTMODE);
				break;
		}		
	}
	mmi_popup_display_simple((WCHAR *)get_string(STR_GLOBAL_DONE), MMI_EVENT_SUCCESS, GRP_ID_ROOT, 0);
}
#endif

static int fwh_actionbar_item_get_value(int item)
{
	fwh_actionbar_item *draw_item = NULL;
	
	if (item >= ACTIONBAR_ITEMS || item < 0)
		return ACTIONBAR_UNAVAILABLE;

	draw_item = &fwh_actionbar_items_arr[item];
	switch(draw_item->item)
	{
#if (MMI_MAX_SIM_NUM >= 2)
		case AB_ITEM_SIMCARD_1:
		case AB_ITEM_SIMCARD_2:
		{
			int sim_card_no = srv_sim_ctrl_get_num_of_inserted();
			if (fwh_flightmode_enabled() == KAL_TRUE)
				return ACTIONBAR_DISABLE;
			if (sim_card_no > 0)
			{
				if (draw_item->item == AB_ITEM_SIMCARD_1)
				{
					if (srv_sim_ctrl_get_unavailable_cause(MMI_SIM1) != SRV_SIM_CTRL_UA_CAUSE_NOT_INSERTED
					 && srv_sim_ctrl_get_unavailable_cause(MMI_SIM1) != SRV_SIM_CTRL_UA_CAUSE_RECOVERY)
						return (srv_mode_switch_get_current_mode() & SRV_MODE_SWITCH_SIM1) ? ACTIONBAR_ON:ACTIONBAR_OFF;
					else
						return ACTIONBAR_DISABLE;
				}
				else
				{
					if (srv_sim_ctrl_get_unavailable_cause(MMI_SIM2) != SRV_SIM_CTRL_UA_CAUSE_NOT_INSERTED
					 && srv_sim_ctrl_get_unavailable_cause(MMI_SIM2) != SRV_SIM_CTRL_UA_CAUSE_RECOVERY)
						return (srv_mode_switch_get_current_mode() & SRV_MODE_SWITCH_SIM2) ? ACTIONBAR_ON:ACTIONBAR_OFF;
					else
						return ACTIONBAR_DISABLE;
				}
			}
			else
			{
				return ACTIONBAR_DISABLE;
			}
		}
#endif
		case AB_ITEM_FLIGHT:
			return (fwh_flightmode_enabled() == KAL_TRUE)?ACTIONBAR_ON:ACTIONBAR_OFF;
#ifdef __MMI_BT_SUPPORT__
		case AB_ITEM_BT:
			return (srv_bt_cm_get_power_status() == SRV_BT_CM_POWER_ON?ACTIONBAR_ON:ACTIONBAR_OFF);
#endif
		case AB_ITEM_PROFILE:
			return srv_prof_get_activated_profile();
#ifdef __FWH_FEATURE_TORCH__
		case AB_ITEM_TORCH:
			return (fwh_custom_toch_enable == KAL_TRUE?ACTIONBAR_ON:ACTIONBAR_OFF);
#endif
		default:
			return ACTIONBAR_NOVALUE;
	}
}


static void fwh_actionbar_get_x_y(S32* x,S32* y,S32 item)
{
	int remainder = item%ACTIONBAR_ITEM_PER_ROW;
	int item_w = GDI_LCD_WIDTH/ACTIONBAR_ITEM_PER_ROW;
	if (x) 
		*x = remainder*item_w;
	if (y)
		*y = ((item/ACTIONBAR_ITEM_PER_ROW)*ACTIONBAR_ITEM_HEIGHT)+MMI_STATUS_BAR_HEIGHT;
}

static void fwh_actionbar_scrolling_text_timer_callback(void)
{
    /*----------------------------------------------------------------*/
    /* Local Variables                                                */
    /*----------------------------------------------------------------*/

    /*----------------------------------------------------------------*/
    /* Code Body                                                      */
    /*----------------------------------------------------------------*/
    gui_handle_scrolling_text(&fwh_actionbar_scrooling_text);
}

static void fwh_actionbar_scrolling_text_background(S32 x1, S32 y1, S32 x2, S32 y2)
{
    gui_draw_filled_area(x1,y1,x2,y2, current_MMI_theme->list_selected_item_filler);    
}


static void fwh_actionbar_draw_item(S32 item, S32 value)
{
	fwh_actionbar_item *draw_item = NULL;
	S32 x = 0, y = 0;
	S32 w = GDI_LCD_WIDTH/ACTIONBAR_ITEM_PER_ROW, h = ACTIONBAR_ITEM_HEIGHT;
	S32 text_w = 0, text_h = 0;
	S32 text_max_w = w - ACTIONBAR_ICON_SIZE;
	S32 text_w2 = 0, text_h2 = 0;
	UI_string_type str = NULL;
	UI_string_type str2 = NULL;
	S32 text_middle = 0;
	PU8 img;

	if (fwh_actionbar_sel_item_is_Scrooling == KAL_TRUE)
	{
		gui_scrolling_text_stop(&fwh_actionbar_scrooling_text);
    	gui_cancel_timer(fwh_actionbar_scrolling_text_timer_callback);
		fwh_actionbar_sel_item_is_Scrooling = KAL_FALSE;
	}

	if (item >= ACTIONBAR_ITEMS)
		return;

	fwh_actionbar_get_x_y(&x, &y, item);
	
	draw_item = &fwh_actionbar_items_arr[item];
	str = (UI_string_type)GetString(draw_item->string);
	if (draw_item->item == AB_ITEM_PROFILE)
		img = GetImage(IMG_ID_FWH_ACTIONBAR_PRF_RING+(value-SRV_PROF_PROFILE_1));
	else
		img = GetImage(draw_item->icon);
	
	if (item==fwh_actionbar_sel_item)
		gui_draw_filled_area(x, y, x+w, y+h, current_MMI_theme->list_selected_item_filler);
	else
	{
		gdi_draw_solid_rect(x, y, x+w, y+h, gdi_act_color_from_rgb(255, 160, 160, 160)); 
		if (value != ACTIONBAR_DISABLE)
			gdi_draw_solid_rect(x+1, y+1, x+w-1, y+h-1, gdi_act_color_from_rgb(255, 192, 192, 192)); 
	}
	
	gdi_image_draw_blend2layers(x, y, img);
	
	gui_set_font(&MMI_small_font);
	gui_measure_string(str, &text_w, &text_h);

	if (value != ACTIONBAR_DISABLE && value != ACTIONBAR_NOVALUE)
	{
		if (draw_item->item == AB_ITEM_PROFILE)
			str2 = (UI_string_type)GetString(STR_ID_PROF_GENERAL+(value-SRV_PROF_PROFILE_1));
		else
			str2 = (UI_string_type)GetString((value == 1)?STR_GLOBAL_ON:STR_GLOBAL_OFF);
		gui_measure_string(str2, &text_w2, &text_h2);
	}

	text_middle = y+((h-(text_h + text_h2))>>1);

	if (item!=fwh_actionbar_sel_item)
	{
		int text_drawing_w = (text_w>text_max_w)?text_max_w:text_w;
		if (mmi_fe_get_r2l_state())
				gui_print_truncated_text(x+w, text_middle, text_drawing_w, str);
			else
				gui_print_truncated_text(x+ACTIONBAR_ICON_SIZE, text_middle, text_drawing_w, str);
	}
	else
	{
		if (text_w<text_max_w/2)
		{
			if (mmi_fe_get_r2l_state())
				gui_print_truncated_text(x+w, text_middle, text_w, str);
			else
				gui_print_truncated_text(x+ACTIONBAR_ICON_SIZE, text_middle, text_w, str);
		}
		else
		{
			int text_drawing_w = (text_w>text_max_w)?text_max_w:text_w;
			fwh_actionbar_sel_item_is_Scrooling = KAL_TRUE;
			gui_create_scrolling_text(&fwh_actionbar_scrooling_text,
									  ((mmi_fe_get_r2l_state()==1)?(x+w-text_drawing_w):(x+ACTIONBAR_ICON_SIZE)),
									  text_middle,
									  text_drawing_w,
									  text_h,
									  str,
									  fwh_actionbar_scrolling_text_timer_callback,
									  fwh_actionbar_scrolling_text_background,
									  gui_color(255, 255, 255),
									  gui_color(0, 0, 255));
			fwh_actionbar_scrooling_text.flags &= ~UI_SCROLLING_TEXT_BORDERED_TEXT;
			gui_show_scrolling_text(&fwh_actionbar_scrooling_text);
		}
	}
	
	if (value != ACTIONBAR_DISABLE)
	{
		if (mmi_fe_get_r2l_state())
			gui_print_truncated_text(x+w, text_middle+text_h, text_w, str2);
		else
			gui_print_truncated_text(x+ACTIONBAR_ICON_SIZE, text_middle+text_h, text_w, str2);
	}
}

static void fwh_actionbar_dpad_up(void)
{
	int backup = fwh_actionbar_sel_item;

	fwh_actionbar_sel_item -= ACTIONBAR_ITEM_PER_ROW;

	if (fwh_actionbar_item_get_value(fwh_actionbar_sel_item) == ACTIONBAR_DISABLE)
	{
		do
		{
			fwh_actionbar_sel_item -= ACTIONBAR_ITEM_PER_ROW;
		} while(fwh_actionbar_item_get_value(fwh_actionbar_sel_item) == ACTIONBAR_DISABLE);
	}

	if (fwh_actionbar_sel_item < 0)
	{ //act as goto homescreen
		fwh_actionbar_sel_item = 0;
		fwh_actionbar_exit();
		return;
	}

	fwh_actionbar_draw_item(backup, fwh_actionbar_item_get_value(backup));
	fwh_actionbar_draw_item(fwh_actionbar_sel_item, fwh_actionbar_item_get_value(fwh_actionbar_sel_item));

	gui_BLT_double_buffer(0, MMI_STATUS_BAR_HEIGHT, GDI_LCD_WIDTH - 1, GDI_LCD_HEIGHT - MMI_SOFTKEY_BAR_HEIGHT - 1);

	if (fwh_actionbar_sel_item < ACTIONBAR_ITEM_PER_ROW)
	{
		if (fwh_actionbar_is_display_up == KAL_FALSE)
		{
			fwh_actionbar_is_display_up = KAL_TRUE;
		}
	}

	fwh_actionbar_draw_goback_icon();
}

static void fwh_actionbar_dpad_down(void)
{
	int backup = fwh_actionbar_sel_item;

	fwh_actionbar_sel_item += ACTIONBAR_ITEM_PER_ROW;

	if (fwh_actionbar_item_get_value(fwh_actionbar_sel_item) == ACTIONBAR_DISABLE)
	{
		do
		{
			fwh_actionbar_sel_item += ACTIONBAR_ITEM_PER_ROW;
		} while(fwh_actionbar_item_get_value(fwh_actionbar_sel_item) == ACTIONBAR_DISABLE);
	}

	if (fwh_actionbar_sel_item >= ACTIONBAR_ITEMS)
	{
		fwh_actionbar_sel_item = backup;
		return;
	}

	fwh_actionbar_draw_item(backup, fwh_actionbar_item_get_value(backup));
	fwh_actionbar_draw_item(fwh_actionbar_sel_item, fwh_actionbar_item_get_value(fwh_actionbar_sel_item));

	gui_BLT_double_buffer(0, MMI_STATUS_BAR_HEIGHT, GDI_LCD_WIDTH - 1, GDI_LCD_HEIGHT - MMI_SOFTKEY_BAR_HEIGHT - 1);
	
	if (fwh_actionbar_sel_item >= ACTIONBAR_ITEM_PER_ROW)
	{
		if (fwh_actionbar_is_display_up == KAL_TRUE)
		{
			fwh_actionbar_is_display_up = KAL_FALSE;
		}
	}

	fwh_actionbar_draw_goback_icon();
}

static void fwh_actionbar_dpad_left(void)
{
	int backup = fwh_actionbar_sel_item;

	fwh_actionbar_sel_item -= 1;

	if (fwh_actionbar_item_get_value(fwh_actionbar_sel_item) == ACTIONBAR_DISABLE)
	{
		do
		{
			fwh_actionbar_sel_item -= 1;
		} while(fwh_actionbar_item_get_value(fwh_actionbar_sel_item) == ACTIONBAR_DISABLE);
	}


	if (fwh_actionbar_sel_item < 0)
	{
		fwh_actionbar_sel_item = backup;
		return;
	}

	fwh_actionbar_draw_item(backup, fwh_actionbar_item_get_value(backup));
	fwh_actionbar_draw_item(fwh_actionbar_sel_item, fwh_actionbar_item_get_value(fwh_actionbar_sel_item));

	gui_BLT_double_buffer(0, MMI_STATUS_BAR_HEIGHT, GDI_LCD_WIDTH - 1, GDI_LCD_HEIGHT - MMI_SOFTKEY_BAR_HEIGHT - 1);
	
	if (fwh_actionbar_sel_item < ACTIONBAR_ITEM_PER_ROW)
	{
		if (fwh_actionbar_is_display_up == KAL_FALSE)
		{
			fwh_actionbar_is_display_up = KAL_TRUE;
		}
	}
	
	fwh_actionbar_draw_goback_icon();
}

static void fwh_actionbar_dpad_right(void)
{
	int backup = fwh_actionbar_sel_item;

	fwh_actionbar_sel_item += 1;

	if (fwh_actionbar_item_get_value(fwh_actionbar_sel_item) == ACTIONBAR_DISABLE)
	{
		do
		{
			fwh_actionbar_sel_item += 1;
		} while(fwh_actionbar_item_get_value(fwh_actionbar_sel_item) == ACTIONBAR_DISABLE);
	}

	if (fwh_actionbar_sel_item >= ACTIONBAR_ITEMS)
	{
		fwh_actionbar_sel_item = backup;
		return;
	}
	
	fwh_actionbar_draw_item(backup, fwh_actionbar_item_get_value(backup));
	fwh_actionbar_draw_item(fwh_actionbar_sel_item, fwh_actionbar_item_get_value(fwh_actionbar_sel_item));

	gui_BLT_double_buffer(0, MMI_STATUS_BAR_HEIGHT, GDI_LCD_WIDTH - 1, GDI_LCD_HEIGHT - MMI_SOFTKEY_BAR_HEIGHT - 1);

	if (fwh_actionbar_sel_item >= ACTIONBAR_ITEM_PER_ROW)
	{
		if (fwh_actionbar_is_display_up == KAL_TRUE)
		{
			fwh_actionbar_is_display_up = KAL_FALSE;
		}
	}

	fwh_actionbar_draw_goback_icon();
}

static void fwh_actionbar_lsk(void)
{
	fwh_actionbar_item *draw_item = NULL;
	
	if (fwh_actionbar_sel_item >= ACTIONBAR_ITEMS || fwh_actionbar_sel_item < 0)
		return;

	draw_item = &fwh_actionbar_items_arr[fwh_actionbar_sel_item];

	switch (draw_item->item)
	{
		case AB_ITEM_LOCK:
			mmi_idle_display();
			mmi_scr_locker_launch();
			break;
		case AB_ITEM_POWER:
			srv_shutdown_normal_start(0);
			break;
#if (MMI_MAX_SIM_NUM >= 2)
		case AB_ITEM_SIMCARD_1:
			fwh_actionbar_set_sim1();
			break;
		case AB_ITEM_SIMCARD_2:
			fwh_actionbar_set_sim2();
			break;	
#endif
		case AB_ITEM_FLIGHT:
		{
			S16 Err = 0;
			U8 is_flightmode = 0;
			ReadValue(NVRAM_FWH_SWITCH_IS_FLIGHTMODE, &is_flightmode, DS_BYTE, &Err);
			if (Err == NVRAM_READ_SUCCESS)
			{
				fwh_flightmode_set((is_flightmode)?0:1, is_flightmode);
				mmi_popup_display_simple((WCHAR *)get_string(STR_GLOBAL_DONE), MMI_EVENT_SUCCESS, GRP_ID_ROOT, 0);
			}
			break;
		}
#ifdef __MMI_BT_SUPPORT__
		case AB_ITEM_BT:
		{
		    MMI_ID group_id = GRP_ID_INVALID;
		    MMI_ID scrn_id  = GRP_ID_INVALID;
		    mmi_frm_get_active_scrn_id(&group_id, &scrn_id);
			mmi_bt_power_switching(group_id);
			break;
		}
#endif
		case AB_ITEM_PROFILE:
			mmi_profiles_entry_main_screen();
			break;
#ifdef __FWH_FEATURE_TORCH__
		case AB_ITEM_TORCH:
			fwh_idle_switch_torch();
			break;
#endif
		default:
			break;
	}
}

static void fwh_actionbar_draw(dm_coordinates* c)
{
	GDI_HANDLE hdl = NULL;
	int curr_i = 0;

	hdl = dm_get_layer_handle(1);
	gdi_layer_push_and_set_active(hdl);
	gui_set_clip(0, MMI_STATUS_BAR_HEIGHT, GDI_LCD_WIDTH - 1, GDI_LCD_HEIGHT - MMI_SOFTKEY_BAR_HEIGHT - 1);
	gui_draw_filled_area(0, MMI_STATUS_BAR_HEIGHT, GDI_LCD_WIDTH - 1, GDI_LCD_HEIGHT - MMI_SOFTKEY_BAR_HEIGHT - 1, current_MMI_theme->general_background_filler);
	for (curr_i = 0; curr_i<ACTIONBAR_ITEMS;curr_i++)
		fwh_actionbar_draw_item(curr_i, fwh_actionbar_item_get_value(curr_i));
	gdi_layer_pop_and_restore_active();
	gui_BLT_double_buffer(0, MMI_STATUS_BAR_HEIGHT, GDI_LCD_WIDTH - 1, GDI_LCD_HEIGHT - MMI_SOFTKEY_BAR_HEIGHT - 1);
}

void fwh_actionbar_exit(void)
{
    /*----------------------------------------------------------------*/
    /* Local Variables                                                */
    /*----------------------------------------------------------------*/

    /*----------------------------------------------------------------*/
    /* Code Body                                                      */
    /*----------------------------------------------------------------*/    

	fwh_actionbar_sel_item = 0;
	fwh_actionbar_is_display_up = KAL_FALSE;
	if (fwh_actionbar_sel_item_is_Scrooling == KAL_TRUE)
	{
		gui_scrolling_text_stop(&fwh_actionbar_scrooling_text);
    	gui_cancel_timer(fwh_actionbar_scrolling_text_timer_callback);
		fwh_actionbar_sel_item_is_Scrooling = KAL_FALSE;
	}
	gdi_layer_lock_frame_buffer();
    reset_softkeys();
	gdi_layer_unlock_frame_buffer(); 
	mmi_frm_scrn_close_active_id();
}

void fwh_actionbar_enter(void)
{
	/*----------------------------------------------------------------*/
    /* Local Variables                                                */
    /*----------------------------------------------------------------*/
	dm_data_struct my_data;
    /*----------------------------------------------------------------*/
    /* Code Body                                                      */
    /*----------------------------------------------------------------*/

    ShowStatusIconsTitle();  

	EntryNewScreen(SCR_ID_FWH_ACTIONBAR, (FuncPtr)NULL, (FuncPtr)fwh_actionbar_enter, NULL);
    
    dm_add_softkey_id((MMI_STR_ID)0, (MMI_STR_ID)STR_GLOBAL_BACK);

	my_data.s32ScrId = GetActiveScreenId();
	my_data.s32CatId = MMI_FWH_ACTIONBAR_ID;
	my_data.s32flags = DM_NO_TITLE;
	dm_setup_data(&my_data);

	SetKeyHandler(fwh_actionbar_exit, KEY_RSK, KEY_EVENT_UP);
	
	SetKeyHandler(fwh_actionbar_dpad_up, KEY_UP_ARROW, KEY_EVENT_UP);
	SetKeyHandler(fwh_actionbar_dpad_down, KEY_DOWN_ARROW, KEY_EVENT_UP);
	SetKeyHandler(fwh_actionbar_dpad_left, KEY_LEFT_ARROW, KEY_EVENT_UP);
	SetKeyHandler(fwh_actionbar_dpad_right, KEY_RIGHT_ARROW, KEY_EVENT_UP);
	SetKeyHandler(fwh_actionbar_lsk, KEY_LSK, KEY_EVENT_UP);
	SetKeyHandler(fwh_actionbar_lsk, KEY_CSK, KEY_EVENT_UP);

	dm_register_category_controlled_callback(fwh_actionbar_draw);
	
    dm_redraw_category_screen();

	fwh_actionbar_draw_goback_icon();
	SetKeyHandler(fwh_actionbar_exit, KEY_END, KEY_EVENT_DOWN);
	SetKeyHandler(fwh_actionbar_exit, KEY_POWER, KEY_EVENT_DOWN);
}


void fwh_idle_goto_action_bar(void)
{
	/*----------------------------------------------------------------*/
    /* Local Variables                                                */
    /*----------------------------------------------------------------*/

    /*----------------------------------------------------------------*/
    /* Code Body                                                      */
    /*----------------------------------------------------------------*/
	fwh_actionbar_sel_item = 0;
	fwh_actionbar_is_display_up = KAL_TRUE;
	fwh_actionbar_sel_item_is_Scrooling = KAL_FALSE;
	fwh_actionbar_enter();
}
