#include "Schema.h"
#include "Text.h"
#include <map>
#include <stdexcept>

static SchemaHeader const &header() { return *reinterpret_cast<SchemaHeader const *>(schemaTable); }
template <class T> static T const *part(uint32_t offset) { return reinterpret_cast<T const *>(reinterpret_cast<char const *>(schemaTable) + offset); }

Schema const &Schema::version(std::string_view name)
{
    static std::map<std::string, Schema> all;
    if (all.empty()) {
        SchemaHeader const &h = header();
        for (uint32_t i = 0; i < h.nVersions; ++i) {
            Schema s;
            s.v_ = part<SchemaVersion>(h.versions) + i;
            s.objects_ = part<SchemaObject>(h.objects);
            s.fields_ = part<SchemaField>(h.fields);
            s.ranges_ = part<SchemaRange>(h.ranges);
            s.index_ = part<uint32_t>(h.index);
            s.strings_ = part<char>(h.strings);
            all.emplace(std::string(s.text(s.v_->name)), s);
        }
    }
    auto it = all.find(std::string(name));
    if (it == all.end()) throw std::runtime_error("There is no schema for version " + std::string(name));
    return it->second;
}

int Schema::totalObjects() { return static_cast<int>(header().nObjects); }

SchemaObject const *Schema::find(std::string_view name) const
{
    char key[MaxFieldLength];
    size_t n = 0;
    while (!name.empty() && name.back() == ' ') name.remove_suffix(1);
    if (name.empty() || name.size() > sizeof key) return nullptr;
    for (char c : name) key[n++] = upperChar(c);
    std::string_view k(key, n);
    int low = 0, high = nObjects() - 1;
    while (low <= high) {
        int middle = (low + high) / 2;
        SchemaObject const &o = sorted(middle);
        std::string_view other = this->name(o);
        int order = 0;
        for (size_t i = 0; order == 0 && i < n && i < other.size(); ++i) order = static_cast<unsigned char>(k[i]) - static_cast<unsigned char>(upperChar(other[i]));
        if (order == 0) order = static_cast<int>(n) - static_cast<int>(other.size());
        if (order == 0) return &o;
        if (order < 0) high = middle - 1;
        else low = middle + 1;
    }
    return nullptr;
}

FieldInfo Schema::field(SchemaObject const &o, int i) const
{
    if (i > o.nFields) { // repeated field of an extensible object
        FieldInfo r;
        r.alpha = alpha(o, i);
        int n = 0;
        for (int k = o.nFields + 1; k <= i; ++k) n += alpha(o, k) == r.alpha;
        r.name = Text((r.alpha ? "Extended Alpha Field " : "Extended Numeric Field ") + std::to_string(n)).sv();
        return r;
    }
    SchemaField const &f = rawField(o, i);
    FieldInfo r;
    r.name = text(f.name);
    r.defaultValue = text(f.defaultValue);
    r.units = text(f.units);
    r.alpha = f.alpha();
    r.required = f.required();
    r.autosizable = f.flags & SchemaField::AutoSize;
    r.autocalculatable = f.flags & SchemaField::AutoCalculate;
    r.range = f.range ? ranges_ + f.range : nullptr;
    return r;
}
