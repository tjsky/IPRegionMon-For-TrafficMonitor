#include "pch.h"
#include "CustomDrawItem.h"
#include "DataManager.h"

const wchar_t* CCustomDrawItem::GetItemName() const
{
    AFX_MANAGE_STATE(AfxGetStaticModuleState());
    return g_data.StringRes(m_is_proxy ? IDS_PROXY_ITEM_NAME : IDS_DIRECT_ITEM_NAME);
}

const wchar_t* CCustomDrawItem::GetItemId() const
{
    return m_is_proxy ? L"4Tc21hGS_proxy" : L"4Tc21hGS_direct";
}

const wchar_t* CCustomDrawItem::GetItemLableText() const
{
    return g_data.StringRes(m_is_proxy ? IDS_PROXY_LABEL : IDS_DIRECT_LABEL);
}

const wchar_t* CCustomDrawItem::GetItemValueText() const
{
    AFX_MANAGE_STATE(AfxGetStaticModuleState());
    return g_data.GetFormattedItemText(m_is_proxy);
}

const wchar_t* CCustomDrawItem::GetItemValueSampleText() const
{
    AFX_MANAGE_STATE(AfxGetStaticModuleState());

    // TrafficMonitor 每秒用当前任务栏字体与 DPI 重新测量本串（V1.86 起，见
    // TaskBarDlg 的 OnTimer -> CalculateWindowSize），因此这里直接返回「当前实际
    // 显示值 + 两个空格余量」：长 IPv4、长地区名能撑开布局，切换显示格式或城市
    // 变更后下一拍就会跟着收窄/放宽，不再靠写死的样例串估宽。
    // 老版本（V1.85 及更早）只在布局变化时量一次，此时返回真实值同样比写死样例准。
    const wchar_t* value = g_data.GetFormattedItemText(m_is_proxy);
    m_sample_text = (value != nullptr && *value != L'\0') ? value : L"255.255.255.255 (Unknown)";
    m_sample_text += L"  ";
    return m_sample_text.c_str();
}
