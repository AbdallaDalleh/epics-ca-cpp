
#pragma once

#include <string>
#include <optional>
#include <array>
#include <type_traits>
#include <iostream>

#include <cadef.h>

namespace epics {

template <typename> struct is_std_array : std::false_type {};
template <typename U, std::size_t N>
struct is_std_array<std::array<U, N>> : std::true_type {};

template <typename T>
class PV
{
public:
    PV(std::string name, bool init = false, double timeout = 1);
    ~PV();

    std::optional<T> get(int size = 1);
    int  status();

private:
    int  m_status;
    int  m_type;
    int  m_count;
    bool m_init;
    chid m_id;
    T    m_value;
};

template<typename T>
PV<T>::PV(std::string name, bool init, double timeout)
{
    static_assert(std::is_array<T>::value == false, "Invalid template type.");

    m_init = init;
    if (init)
        ca_task_initialize();

    ca_search(name.c_str(), &m_id);
    m_status = ca_pend_io(timeout);
    if (m_status != ECA_NORMAL)
        return;

    m_type = ca_field_type(m_id);
    m_count = ca_element_count(m_id);
}

template<typename T>
PV<T>::~PV()
{
    if (m_init)
        ca_task_exit();
}

template<typename T>
std::optional<T> PV<T>::get(int size)
{
    if (m_status != ECA_NORMAL)
        return std::nullopt;

    if constexpr (epics::is_std_array<T>::value)
        m_status = ca_array_get(m_type, std::min<int>(m_count, m_value.size()), m_id, static_cast<void*>(m_value.data()));
    else
        m_status = ca_array_get(m_type, m_count, m_id, static_cast<void*>(&m_value));

    m_status |= ca_pend_io(1);
    if (m_status != ECA_NORMAL)
        return std::nullopt;

    return m_value;
}

template<typename T>
int PV<T>::status()
{
    return m_status;
}

}
