#pragma once

// 固定容量的顺序栈，用于保存撤销快照。
template <typename T, int Capacity>
class Stack
{
    static_assert(Capacity > 0, "Stack capacity must be positive");

public:
    // 普通压栈在满栈时失败，原有元素保持不变。
    bool push(const T &value)
    {
        if (full())
            return false;

        elements_[(bottom_ + size_) % Capacity] = value;
        ++size_;
        return true;
    }

    // 保留最近的记录，满栈时移动逻辑栈底，新栈顶复用旧栈底位置。
    void pushRecent(const T &value)
    {
        if (full()) {
            bottom_ = (bottom_ + 1) % Capacity;
            --size_;
        }
        push(value);
    }

    // 读取最后压入的元素后缩短有效区间。
    bool pop(T &out)
    {
        if (!top(out))
            return false;
        --size_;
        return true;
    }

    // 从逻辑栈底偏移 size_ - 1，取模处理跨越数组末端的情况。
    bool top(T &out) const
    {
        if (empty())
            return false;

        out = elements_[(bottom_ + size_ - 1) % Capacity];
        return true;
    }

    bool empty() const { return size_ == 0; }
    bool full() const { return size_ == Capacity; }
    int size() const { return size_; }
    void clear() { bottom_ = size_ = 0; }

private:
    T elements_[Capacity]{};
    int bottom_ = 0;
    int size_ = 0;
};
