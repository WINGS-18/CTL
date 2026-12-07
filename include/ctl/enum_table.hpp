#pragma once

#include "ctl/flat_array.hpp"

#include <initializer_list>
#include <type_traits>

namespace ctl {

    template<typename T>
    concept IsEnum = std::is_enum_v<T>;

    template<typename DataType, IsEnum RowEnum, std::size_t RowSize, IsEnum ColEnum = RowEnum, std::size_t ColSize = RowSize>
    class enum_table {
    private:
        flat_array<DataType> m_data;

    public:
        enum_table(std::initializer_list<std::initializer_list<DataType>> data);
        enum_table(flat_array<DataType> data);

        DataType& operator() (const RowEnum row, const ColEnum col);
        const DataType& operator() (const RowEnum row, const ColEnum col) const;

        std::size_t rows() const noexcept;
        std::size_t columns() const noexcept;
        std::size_t size() const noexcept;

        void fill(const DataType& data) noexcept;
    };

}

#include "ctl/enum_table.tpp"