// graph-basic-type.hpp

#pragma once

#include <cstdint>

namespace graph
{
    // struct weight_type;
    using weight_type = int32_t;
    using uid_type = uint32_t;

    const weight_type kInf = 0x7FFFFFFF;
} // namespace graph

// struct graph::weight_type
// {
// private:
//     int32_t weight_;

//     // -1: negative infinte
//     //  0: normal integer
//     //  1: positive infinite
//     int8_t is_infite_ = 0;

//     inline static const int8_t kNInf = -1;
//     inline static const int8_t kNorm = 0;
//     inline static const int8_t kPInf = 1;

// private:
//     constexpr weight_type(const int32_t w, const int8_t i)
//         : weight_(w), is_infite_(i) {}

// public:
//     constexpr weight_type() : weight_(0) {}
//     constexpr weight_type(const int32_t w) : weight_(w) {}
//     constexpr weight_type(const weight_type &other)
//         : weight_(other.weight_), is_infite_(other.is_infite_) {}

//     constexpr weight_type &operator=(int32_t w)
//     {
//         weight_ = w;
//         is_infite_ = false;
//         return *this;
//     }
//     const weight_type &operator=(const weight_type &other)
//     {
//         weight_ = other.weight_;
//         is_infite_ = other.is_infite_;
//         return *this;
//     }

//     constexpr operator int() const
//     {
//         return (this->is_infite_ == 0) ? this->weight_ : ((this->is_infite_ > 0) ? 0x7FFFFFFF : static_cast<int32_t>(0x80000000));
//     }

//     constexpr weight_type operator+(const weight_type &other) const
//     {
//         if (!this->is_infite_ && !other.is_infite_)
//         {
//             return weight_type(this->weight_ + other.weight_);
//         }

//         switch (this->is_infite_ + other.is_infite_)
//         {
//         case -2:
//             return weight_type(0, kNInf);
//             break;

//         case 0:
//             throw std::runtime_error("Cannot add positive infinite and negative infinite!");
//             break;

//         case 2:
//             return weight_type(0, kPInf);
//             break;
//         }

//         return weight_type(0, 0);
//     }
// };