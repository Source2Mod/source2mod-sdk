//========= Copyright © 1996-2005, Valve Corporation, All rights reserved. ============//
//
// Purpose: IBaseMenu bits that cannot live in the header -- they reach for
//          ISource2ModMenus and CCSPlayerController, both of which are only
//          declared by the time the class body is parsed.
//
//=============================================================================//
#include "source2mod/ISource2ModApi.h"
#include "source2mod/ISource2ModMenus.h"
#include "source2mod/ISource2ModPlugin.h"
#include "source2mod/sdk/schema/classes/CCSPlayerController.h"
SOURCE2MOD_GLOBALVARS();

std::function<bool(CCSPlayerController*)> IBaseMenu::s_canSelect =
    [](CCSPlayerController*) { return true; };

std::function<void(CCSPlayerController*)> IBaseMenu::s_onSelect =
    [](CCSPlayerController*) {};

ChatMenuOption& IBaseMenu::AddMenuOptionWithCooldown(
    std::string strOptionText,
    std::function<void(CCSPlayerController*, ChatMenuOption&)> action,
    bool bDisabled,
    bool bClose,
    std::function<bool(CCSPlayerController*)> disabledEvaluator)
{
    ChatMenuOption& opt = AddMenuOption(
        std::move(strOptionText),
        [action = std::move(action), bClose](CCSPlayerController* pPlayer, ChatMenuOption& optRef)
        {
            if (s_canSelect && !s_canSelect(pPlayer))
                return;

            action(pPlayer, optRef);

            if (s_onSelect)
                s_onSelect(pPlayer);

            if (bClose)
            {
                if (g_pSource2ModMenus)
                    g_pSource2ModMenus->CloseActiveMenu(pPlayer);

                if (pPlayer)
                    pPlayer->PrintToCenterHtml(optRef.Text.c_str(), 5, true);
            }
        },
        bDisabled);

    opt.DisabledEvaluator = std::move(disabledEvaluator);
    return opt;
}
