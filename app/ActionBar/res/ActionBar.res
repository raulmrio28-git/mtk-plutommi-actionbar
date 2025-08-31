#include "MMI_features.h"
#include "CustResDef.h"


<?xml version="1.0" encoding="UTF-8"?>

<APP id="APP_FWH_ACTIONBAR">

    <!----- Include Area ------------------------------------------------------>
    <INCLUDE file="GlobalResDef.h"/>
    
    <!----- Memory setting----------------------------------------------------->

    <!----- String Resource Area ---------------------------------------------->

	<STRING id="STR_FWH_ACTIONBAR_LOCK"/>
	<STRING id="STR_FWH_ACTIONBAR_POWER"/>
	<STRING id="STR_FWH_ACTIONBAR_SIM1"/>
	<STRING id="STR_FWH_ACTIONBAR_SIM2"/>
	<STRING id="STR_FWH_ACTIONBAR_FLIGHT"/>
	<STRING id="STR_FWH_ACTIONBAR_BT"/>
	<STRING id="STR_FWH_ACTIONBAR_PROFILE"/>
	<STRING id="STR_FWH_ACTIONBAR_TORCH"/>

    <!----- Image Resource Area ----------------------------------------------->
	
	<IMAGE id="IMG_ID_FWH_ACTIONBAR_LOCK">CUST_IMG_PATH"\\\\common\\\\IdleScreen\\\\ActionBar\\\\AB_LOCK.png"</IMAGE>
	<IMAGE id="IMG_ID_FWH_ACTIONBAR_PWR">CUST_IMG_PATH"\\\\common\\\\IdleScreen\\\\ActionBar\\\\AB_PWR.png"</IMAGE>
	<IMAGE id="IMG_ID_FWH_ACTIONBAR_SIM1">CUST_IMG_PATH"\\\\common\\\\IdleScreen\\\\ActionBar\\\\AB_SIM1.png"</IMAGE>
	<IMAGE id="IMG_ID_FWH_ACTIONBAR_SIM2">CUST_IMG_PATH"\\\\common\\\\IdleScreen\\\\ActionBar\\\\AB_SIM2.png"</IMAGE>
	<IMAGE id="IMG_ID_FWH_ACTIONBAR_FLIGHT">CUST_IMG_PATH"\\\\common\\\\IdleScreen\\\\ActionBar\\\\AB_FLIGHT.png"</IMAGE>
	<IMAGE id="IMG_ID_FWH_ACTIONBAR_BT">CUST_IMG_PATH"\\\\common\\\\IdleScreen\\\\ActionBar\\\\AB_BT.png"</IMAGE>
	<IMAGE id="IMG_ID_FWH_ACTIONBAR_PRF_RING">CUST_IMG_PATH"\\\\common\\\\IdleScreen\\\\ActionBar\\\\AB_PRF_RING.png"</IMAGE>
	<IMAGE id="IMG_ID_FWH_ACTIONBAR_PRF_SILENT">CUST_IMG_PATH"\\\\common\\\\IdleScreen\\\\ActionBar\\\\AB_PRF_SILENT.png"</IMAGE>
	<IMAGE id="IMG_ID_FWH_ACTIONBAR_PRF_MEETING">CUST_IMG_PATH"\\\\common\\\\IdleScreen\\\\ActionBar\\\\AB_PRF_MEETING.png"</IMAGE>
	<IMAGE id="IMG_ID_FWH_ACTIONBAR_PRF_OUTDOOR">CUST_IMG_PATH"\\\\common\\\\IdleScreen\\\\ActionBar\\\\AB_PRF_OUTDOOR.png"</IMAGE>
#if !defined(__MMI_BASIC_UI_STYLE__) && !defined(__MMI_PROF_ADD_DEL_PROF_SUPPORT__)
	<IMAGE id="IMG_ID_FWH_ACTIONBAR_PRF_MYSTYLE">CUST_IMG_PATH"\\\\common\\\\IdleScreen\\\\ActionBar\\\\AB_PRF_MYSTLE.png"</IMAGE>
#endif
	<IMAGE id="IMG_ID_FWH_ACTIONBAR_TORCH">CUST_IMG_PATH"\\\\common\\\\IdleScreen\\\\ActionBar\\\\AB_TORCH.png"</IMAGE>

	<IMAGE id="IMG_ID_FWH_ACTIONBAR_BACK">CUST_IMG_PATH"\\\\common\\\\IdleScreen\\\\ActionBar\\\\AM_BACKTOHOME.png"</IMAGE>

    <!----- Screen Resource Area ---------------------------------------------->
    <SCREEN id="GRP_ID_FWH_ACTIONBAR"/>
    <SCREEN id="SCR_ID_FWH_ACTIONBAR"/>

    <!----- Menu Resource Area ------------------------------------------------>


    <!----- Timer Resource Area ---- ------------------------------------------>

    <!------------------------------------------------------Other Resource---------------------------------------------------------->    
   
</APP>


