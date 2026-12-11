#pragma once
#include "PluginInterface.h"
#include <string>

class CCustomDrawItem : public IPluginItem
{
public:
    explicit CCustomDrawItem(bool is_proxy) : m_is_proxy(is_proxy) {}

    // IPluginItem
    virtual const wchar_t* GetItemName() const override;         // 统一名称
    virtual const wchar_t* GetItemId() const override;           // 唯一ID（直/代不同）
    virtual const wchar_t* GetItemLableText() const override;    // 标签文本：直/代
    virtual const wchar_t* GetItemValueText() const override;    // 格式化展示文本
    virtual const wchar_t* GetItemValueSampleText() const override; // 示例地区

private:
    bool m_is_proxy{ false };
    // GetItemValueSampleText 返回的缓冲区。只由主程序 UI 线程访问，
    // 不用 thread_local：DLL 卸载时非平凡析构的 thread_local 可能悬空。
    mutable std::wstring m_sample_text;
};
