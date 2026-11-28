#pragma once
#include "MoonCore/Containers/String.hpp"

namespace MC::Filesystem
{
    class Path
    {
    public:
        Path() noexcept = default;
        Path(String&& src) noexcept : m_Path(Move(src)) {}
        Path(StringView&& src) noexcept : m_Path(src.ToString()) {}
        Path(const String& src) noexcept : m_Path(src) {}
        Path(const StringView& src) noexcept : m_Path(src.ToString()) {}
        Path(const Path&) = default;
        Path(Path&&) noexcept = default;
        ~Path() noexcept = default;

    public:
        Path& operator=(const Path&) = default;
        Path& operator=(Path&&) noexcept = default;

    public:
        StringView AsString() const& noexcept { return m_Path.ToStringView(); }
        String AsString() const && noexcept { return m_Path; }

        void Clear() noexcept
        {
            m_Path.Clear();
        }

        Path& ReplaceExtension(const Path& path) noexcept
        {
            auto start = m_Path.FindLast('.');
            if (start == StringView::NoPosition) 
            {
                m_Path += path.Extension();
                return *this;
            }
            StringView ext = path.Extension();
            auto it = m_Path.Insert(m_Path.CBegin() + start, ext.Begin(), ext.End());
            m_Path.Resize(it - m_Path.Begin());
            return *this;
        }

    public:
        StringView Extension() const & noexcept
        {
            auto start = m_Path.FindLast('.');
            if (start == StringView::NoPosition) return "";
            return m_Path.ToStringView().Substring(start);
        }
        
        String Extension() const && noexcept
        {
            auto start = m_Path.FindLast('.');
            if (start == StringView::NoPosition) return "";
            return m_Path.Substring(start);
        }

        StringView FileName() const & noexcept
        {
            auto start = m_Path.FindLast('/');
            if (start == StringView::NoPosition) return m_Path.ToStringView();
            return m_Path.ToStringView().Substring(start);
        }

        String FileName() const && noexcept
        {
            auto start = m_Path.FindLast('/');
            if (start == StringView::NoPosition) return m_Path;
            return m_Path.Substring(start);
        }

        StringView Stem() const & noexcept
        {
            auto start = m_Path.FindLast('/');
            if (start == StringView::NoPosition) return m_Path.ToStringView();
            auto end = m_Path.FindLast('.', start);
            if (end == StringView::NoPosition) return m_Path.ToStringView().Substring(start);
            return m_Path.ToStringView().Substring(start, end - start);
        }

        String Stem() const && noexcept
        {
            auto start = m_Path.FindLast('/');
            if (start == StringView::NoPosition) return m_Path;
            auto end = m_Path.FindLast('.', start);
            if (end == StringView::NoPosition) return m_Path.Substring(start);
            return m_Path.Substring(start, end - start);
        }

    private:
        String m_Path;
    };

}

MOON_FMT_FORMATTER(MC::Filesystem::Path, "{}", MOON_FMT_FORMATTER_METHOD(AsString));