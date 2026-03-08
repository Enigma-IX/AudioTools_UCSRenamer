#pragma once
#include <pybind11/embed.h>
#include <pybind11/stl.h>
#include <string>
#include <memory>

namespace py = pybind11;

class PythonBinding
{
public:
    PythonBinding() = default;
    ~PythonBinding() = default;

    void Initialize(const std::string& scriptsDirectory = ".");
    void Shutdown();

    template<typename TReturn, typename... TArgs>
    TReturn ExecuteFunction(const std::string& moduleName,
                            const std::string& functionName,
                            TArgs&&... args)
    {
        py::module_ module = py::module_::import(moduleName.c_str());
        return module.attr(functionName.c_str())(std::forward<TArgs>(args)...).template cast<TReturn>();
    }

private:
    std::unique_ptr<py::scoped_interpreter> m_interpreter;
};