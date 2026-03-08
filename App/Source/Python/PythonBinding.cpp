#include "PythonBinding.h"

void PythonBinding::Initialize(const std::string& scriptsDirectory)
{
    if (m_interpreter)
        return;

    m_interpreter = std::make_unique<py::scoped_interpreter>();
    py::module_::import("sys").attr("path").attr("append")(scriptsDirectory);
}

void PythonBinding::Shutdown()
{
    m_interpreter.reset();
}