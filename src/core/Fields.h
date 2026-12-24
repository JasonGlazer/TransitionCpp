// Lists of field values, numbered from 1 like the fields in the IDD.
#pragma once
#include "Text.h"
#include <deque>
#include <stdexcept>
#include <vector>

// FieldList: the alpha or numeric fields stored with an object that was read from the IDF.
class FieldList
{
public:
    Text operator[](int i) const { return i >= 1 && i <= n_ ? p_[i - 1] : Text(); }
    struct Range { FieldList const &list; int first, last; };
    Range operator()(int first, int last) const { return {*this, first, last}; }
    void set(int i, Text const &value) { if (i > n_) resize(i); p_[i - 1] = value; }
    int size() const { return n_; }
    void resize(int n)
    {
        if (n > capacity_) {
            capacity_ = n < 8 ? 8 : n + n / 2;
            Text *p = static_cast<Text *>(arenaAllocate(capacity_ * sizeof(Text)));
            for (int i = 0; i < n_; ++i) p[i] = p_[i];
            p_ = p;
        }
        for (int i = n_; i < n; ++i) p_[i] = Text();
        n_ = n;
    }

private:
    Text *p_ = nullptr;
    int n_ = 0, capacity_ = 0;
};

// Fields: a work area for one object.  Reading a field that was never set gives a blank and writing
// past the end extends it, so rules never need to worry about how many fields the user entered.
//     out[3] = "Yes";                      one field
//     out(4, nFields + 1) = in(3, nFields);  a run of fields
//     out(5, 7) = "";                      blank a run of fields
class Fields
{
public:
    class Range
    {
    public:
        Range(Fields &f, int first, int last) : f_(f), first_(first), last_(last) {}
        Range(Range const &) = default;
        Range &operator=(Range const &from)
        {
            int n = last_ - first_ + 1;
            if (n <= 0) return *this;
            f_[last_]; // make room
            if (&f_ == &from.f_ && first_ > from.first_) {
                for (int i = n - 1; i >= 0; --i) f_[first_ + i] = from.f_.get(from.first_ + i);
            } else {
                for (int i = 0; i < n; ++i) f_[first_ + i] = from.f_.get(from.first_ + i);
            }
            return *this;
        }
        Range &operator=(FieldList::Range const &from)
        {
            for (int i = first_; i <= last_; ++i) f_[i] = from.list[from.first + i - first_];
            return *this;
        }
        Range &operator=(Text const &value) { for (int i = first_; i <= last_; ++i) f_[i] = value; return *this; }

    private:
        Fields &f_;
        int first_, last_;
    };

    Fields() { v_.reserve(Limit); } // never reallocates, so references to fields stay valid
    Fields(Fields const &) = delete;
    Fields &operator=(Fields const &o) { v_.assign(o.v_.begin(), o.v_.end()); return *this; }

    Text &operator[](int i)
    {
        if (i < 1) return dummy_ = Text();
        if (i > static_cast<int>(v_.size())) {
            if (i > Limit) throw std::runtime_error("an object has more than 1,000,000 fields");
            v_.resize(i);
        }
        return v_[i - 1];
    }
    Text get(int i) const { return i >= 1 && i <= static_cast<int>(v_.size()) ? v_[i - 1] : Text(); }
    Range operator()(int first, int last) { return Range(*this, first, last); }
    void clear() { v_.clear(); }

private:
    static constexpr int Limit = 1000000; // a schedule with a value for every few minutes of a year has about 100,000
    std::vector<Text> v_;
    Text dummy_;
};

// List: any other values, numbered from 1.  It grows as needed.
template <class T> class List
{
public:
    List() = default;
    explicit List(int n) : v_(n < 0 ? 0 : n) {}
    T &operator[](int i)
    {
        if (i < 1) return dummy_ = T();
        if (i > static_cast<int>(v_.size())) v_.resize(i);
        return v_[i - 1];
    }
    int size() const { return static_cast<int>(v_.size()); }
    void add(T const &value) { v_.push_back(value); }
    void clear() { v_.clear(); }
    auto begin() { return v_.begin(); }
    auto end() { return v_.end(); }
    auto begin() const { return v_.begin(); }
    auto end() const { return v_.end(); }

private:
    std::deque<T> v_; // a deque, so that references stay valid and List<bool> works
    T dummy_{};
};

// Position of a text in a list, ignoring case; 0 if it is not there.
inline int position(std::string_view text, List<Text> const &list)
{
    int i = 0;
    for (Text const &t : list) {
        ++i;
        if (same(t, text)) return i;
    }
    return 0;
}

// The same for a list of structures: position(name, components, &Component::name)
template <class T> int position(std::string_view text, List<T> const &list, Text T::*member)
{
    int i = 0;
    for (T const &t : list) {
        ++i;
        if (same(t.*member, text)) return i;
    }
    return 0;
}
