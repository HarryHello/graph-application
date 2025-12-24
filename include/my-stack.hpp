// my-stack.hpp

#pragma once

#include <memory>
#include <stdexcept>

namespace my_stl
{
    template <typename T>
    class Stack
    {
        struct Node
        {
            T val;
            std::unique_ptr<Node> next;

            Node() : val{}, next(nullptr) {}
            Node(T val_) : val(std::move(val_)), next(nullptr) {}
        };

        size_t size_;
        std::unique_ptr<Node> dummyhead_;

    public:
        Stack() : size_(0), dummyhead_(std::make_unique<Node>()) {}

        void push(const T &val)
        {
            auto new_node = std::make_unique<Node>(val);
            new_node->next = std::move(this->dummyhead_->next);
            this->dummyhead_->next = std::move(new_node);
            ++size_;
        }

        void push(T &&val)
        {
            auto new_node = std::make_unique<Node>(std::move(val));
            new_node->next = std::move(this->dummyhead_->next);
            this->dummyhead_->next = std::move(new_node);
            ++size_;
        }

        void pop()
        {
            if (this->dummyhead_->next == nullptr)
            {
                throw std::out_of_range("Stack is empty!");
            }
            this->dummyhead_->next = std::move(this->dummyhead_->next->next);
            --size_;
        }

        const T &top() const
        {
            if (this->dummyhead_->next == nullptr)
            {
                throw std::out_of_range("Stack is empty!");
            }
            return this->dummyhead_->next->val;
        }

        T &top()
        {
            if (this->dummyhead_->next == nullptr)
            {
                throw std::out_of_range("Stack is empty!");
            }
            return this->dummyhead_->next->val;
        }

        size_t size() const
        {
            return this->size_;
        }

        bool empty() const
        {
            return this->dummyhead_->next == nullptr;
        }
    };

} // namespace my_stl
