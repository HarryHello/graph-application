// bimap.hpp

#pragma once

#include <unordered_map>

namespace my_stl
{
    template <typename KeyType, typename ValType,
              template <typename, typename> class Underly = std::unordered_map>
    class Bimap;
}

template <typename KeyType, typename ValType,
          template <typename, typename> class Underly>
class my_stl::Bimap
{
public:
    using ForwardMap = Underly<KeyType, ValType>;
    using ReverseMap = Underly<ValType, KeyType>;

private:
    ForwardMap forward_;
    ReverseMap reverse_;

public:
    // 返回前向容器
    const ForwardMap &left() const { return this->forward_; }

    // 返回后向容器
    const ReverseMap &right() const { return this->reverse_; }

    // 插入键值对, 覆盖原值
    void set(const KeyType &key, const ValType &val);

    // 插入键值对, 若键或值已存在返回 false 且不覆盖
    bool insert(const KeyType &key, const ValType &val);

    // 计数键 (0 or 1)
    size_t count_by_key(const KeyType &key) const { return this->forward_.count(key); }

    // 计数值 (0 or 1)
    size_t count_by_val(const ValType &val) const { return this->reverse_.count(val); }

    // 按键删除
    bool erase_by_key(const KeyType &key);

    // 按值删除
    bool erase_by_val(const ValType &val);
};

template <typename KeyType, typename ValType,
          template <typename, typename> class Underly>
inline bool my_stl::Bimap<KeyType, ValType, Underly>::insert(const KeyType &key, const ValType &val)
{
    if (forward_.find(key) != forward_.end() || reverse_.find(val) != reverse_.end())
    {
        return false;
    }

    forward_[key] = val;
    reverse_[val] = key;

    return true;
}

template <typename KeyType, typename ValType,
          template <typename, typename> class Underly>
inline void my_stl::Bimap<KeyType, ValType, Underly>::set(const KeyType &key, const ValType &val)
{
    if (forward_.find(key) != forward_.end())
    {
        const ValType &old_val = forward_.at(key);
        reverse_.erase(old_val);
    }

    if (reverse_.find(val) != reverse_.end())
    {
        const KeyType &old_key = reverse_.at(val);
        forward_.erase(old_key);
    }

    forward_[key] = val;
    reverse_[val] = key;
}

template <typename KeyType, typename ValType,
          template <typename, typename> class Underly>
inline bool my_stl::Bimap<KeyType, ValType, Underly>::erase_by_key(const KeyType &key)
{
    auto it = forward_.find(key);
    if (it == forward_.end())
    {
        return false;
    }

    const ValType &val = it->second;
    forward_.erase(it);
    reverse_.erase(val);
    return true;
}

template <typename KeyType, typename ValType,
          template <typename, typename> class Underly>
inline bool my_stl::Bimap<KeyType, ValType, Underly>::erase_by_val(const ValType &val)
{
    auto it = reverse_.find(val);
    if (it == reverse_.end())
    {
        return false;
    }

    const KeyType &key = it->second;
    reverse_.erase(it);
    forward_.erase(key);
    return true;
}