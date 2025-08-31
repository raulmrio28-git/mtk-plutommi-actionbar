# MTK actionbar for Plutommi

![./demo.gif](./demo.gif)

## EN

This is source code to addon actionbar feature in plutommi.

During idle, if user wants to quick change setting without mainmenu, the user can use actionbar quick shortcut to change setting like network, profile, lock device, power...

### Usage

1. Download the package, must copy the following items to the folders:

```
1. app -> plutommi\FwhApp
2. res_image -> plutommi\Customer\Images\PLUTO<DISPLAY RESOLUTION>\common\IdleScreen\Actionbar
3. res_string.xls -> must add by MCT to ref_list.txt
```

2. Add wgui define in:

2.1 plutommi\Framework\GUI\GUI_INC\wgui_categories_enum.h -> MMI_CATEGORY_ID_LIST

```
MMI_FWH_ACTIONBAR_ID,
```

after MMI_CATEGORY_END

2.2 plutommi\mmi\Inc\mmi_pluto_res_range_def.h

```c
MMI_RES_DECLARE(APP_FWH_ACTIONBAR, 50, ".\\FwhApp\\ActionBar\\res")
#define FWH_ACTIONBAR_BASE					((U16) GET_RESOURCE_BASE(APP_FWH_ACTIONBAR))
#define FWH_ACTIONBAR_BASE_MAX					((U16) GET_RESOURCE_MAX(APP_FWH_ACTIONBAR))
```

3. To handle softkey for actionbar, must configure as follow:

3.1 plutommi\mmi\Idle\IdleSrc\idlecommon.c

```c
#include "ActionBar.h"
```

3.2 in mmi_idle_set_navigation_key_hdlr:

```c
SetKeyHandler(fwh_idle_goto_action_bar, KEY_DOWN_ARROW, KEY_EVENT_DOWN);
```

## CN

这是在plutommi中添加actionbar功能的源代码。

在空闲状态下，如果用户想在没有主菜单的情况下快速更改设置，可以使用操作栏快捷方式更改网络、配置文件、锁定设备、电源等设置。。。

### 使用方法

1. 下载包时，必须将以下项目复制到文件夹中：

```
1. app -> plutommi\FwhApp
2. res_image -> plutommi\Customer\Images\PLUTO<显示分辨率>\common\IdleScreen\Actionbar
3. res_string.xls -> 必须通过MCT添加到ref_list.txt中
```

2. 在以下位置添加wgui定义：

2.1 plutommi\Framework\GUI\GUI_INC\wgui_categories_enum.h->MMI_CATEGORY_ID_LIST

```
MMI_FWH_ACTIONBAR_ID，
```

在MMI_CATEGORY_END之后

3. 要处理操作栏的软键，必须按如下方式配置：

3.1 plutommi\mmi\Idle\IdleSrc\Idle-common.c

```c
#include "ActionBar.h"
```

3.2 在mmi_idle_set_navigation_key_hdlr中：

```c
SetKeyHandler(fwh_idle_goto_action_bar, KEY_DOWN_ARROW, KEY_EVENT_DOWN);
```

## Important

Some functions (e.g. torch) must be implemented by yourself!

有些功能（如手电筒）必须自己实现！