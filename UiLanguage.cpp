#include "pch.h"
#include "UiLanguage.h"
#include <atomic>

extern "C" IMAGE_DOS_HEADER __ImageBase;

namespace
{
    std::atomic<LANGID> language{ UiLanguage::English };
    const void* Resource(LPCWSTR type, UINT id, LANGID selected)
    {
        const auto module = reinterpret_cast<HMODULE>(&__ImageBase);
        HRSRC resource = FindResourceExW(module, type, MAKEINTRESOURCEW(id), selected);
        if (!resource && selected != UiLanguage::English)
            resource = FindResourceExW(module, type, MAKEINTRESOURCEW(id), UiLanguage::English);
        if (!resource) return nullptr;
        return LockResource(LoadResource(module, resource));
    }
}

LANGID UiLanguage::Get() { return language.load(); }

void UiLanguage::Initialize(LANGID hostLanguage)
{
    // TrafficMonitor 的 ITrafficMonitor::GetLanguageId() 返回的是设置里的
    // LanguageInfo::language_id；当语言为默认的「跟随系统」时该结构为空，
    // 返回值就是 0，而不是任何语言 ID。此时退回系统 UI 语言——这也正是
    // 宿主自己解析「跟随系统」时用的依据。
    //
    // 非 0 的值既可能是 LANGID（内置语言块）也可能是 LCID（外部语言文件经
    // LocaleNameToLCID 换算，如 zh-CN=0x0804、zh-Hans=0x0004），两者主语言
    // ID 一致，用 PRIMARYLANGID 统一判断即可。
    LANGID effective = hostLanguage;
    if (effective == 0)
        effective = ::GetUserDefaultUILanguage();

    // Only Simplified Chinese and English templates are shipped. Other host
    // languages use English; Chinese variants reuse the existing Chinese UI.
    language = PRIMARYLANGID(effective) == LANG_CHINESE ? Chinese : English;
}

std::wstring UiLanguage::Text(UINT id, LANGID selected)
{
    const auto* text = static_cast<const wchar_t*>(Resource(RT_STRING, (id >> 4) + 1, selected));
    if (!text) return {};
    for (UINT index = 0; index < (id & 15); ++index) text += 1 + *text;
    if (!*text && selected != English) return Text(id, English);
    return std::wstring(text + 1, *text);
}

LPCDLGTEMPLATE UiLanguage::Dialog(UINT id)
{
    return static_cast<LPCDLGTEMPLATE>(Resource(RT_DIALOG, id, Get()));
}
