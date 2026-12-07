#pragma once

#include "ctl/enum_table.hpp"
#include "ctl/core/assert.hpp"

#include <cstddef>
#include <initializer_list>
#include <utility>

namespace ctl {

    template<typename DataType, IsEnum RowEnum, std::size_t RowSize, IsEnum ColEnum, std::size_t ColSize>
    enum_table<DataType, RowEnum, RowSize, ColEnum, ColSize>::enum_table(flat_array<DataType> data)
        : m_data(std::move(data)) {

        CTL_ASSERT(m_data.rows() == RowSize, "flat_array row count does not match enum_table RowSize");
        CTL_ASSERT(m_data.columns() == ColSize, "flat_array column count does not match enum_table ColSize");
    }
    
    template<typename DataType, IsEnum RowEnum, std::size_t RowSize, IsEnum ColEnum, std::size_t ColSize>
    enum_table<DataType, RowEnum, RowSize, ColEnum, ColSize>::enum_table(std::initializer_list<std::initializer_list<DataType>> data)
        : m_data(data) {

        CTL_ASSERT(m_data.rows() == RowSize, "flat_array row count does not match enum_table RowSize");
        CTL_ASSERT(m_data.columns() == ColSize, "flat_array column count does not match enum_table ColSize");
    }
    
    template<typename DataType, IsEnum RowEnum, std::size_t RowSize, IsEnum ColEnum, std::size_t ColSize>
    DataType& enum_table<DataType, RowEnum, RowSize, ColEnum, ColSize>::operator() (const RowEnum row, const ColEnum col) {
        return m_data(static_cast<std::size_t> (row), static_cast<std::size_t> (col));
    }

    template<typename DataType, IsEnum RowEnum, std::size_t RowSize, IsEnum ColEnum, std::size_t ColSize>
    const DataType& enum_table<DataType, RowEnum, RowSize, ColEnum, ColSize>::operator() (const RowEnum row, const ColEnum col) const {
        return m_data(static_cast<std::size_t> (row), static_cast<std::size_t> (col));
    }

    template<typename DataType, IsEnum RowEnum, std::size_t RowSize, IsEnum ColEnum, std::size_t ColSize>
    std::size_t enum_table<DataType, RowEnum, RowSize, ColEnum, ColSize>::rows() const noexcept {
        return m_data.rows();
    }

    template<typename DataType, IsEnum RowEnum, std::size_t RowSize, IsEnum ColEnum, std::size_t ColSize>
    std::size_t enum_table<DataType, RowEnum, RowSize, ColEnum, ColSize>::columns() const noexcept {
        return m_data.columns();
    }

    template<typename DataType, IsEnum RowEnum, std::size_t RowSize, IsEnum ColEnum, std::size_t ColSize>
    std::size_t enum_table<DataType, RowEnum, RowSize, ColEnum, ColSize>::size() const noexcept {
        return RowSize * ColSize;
    }

    template<typename DataType, IsEnum RowEnum, std::size_t RowSize, IsEnum ColEnum, std::size_t ColSize>
    void enum_table<DataType, RowEnum, RowSize, ColEnum, ColSize>::fill(const DataType& data) noexcept {
        m_data.fill(data);
    }


}
