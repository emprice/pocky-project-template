#include "project.h"
#include "pocky_api.h"

#define PY_ARRAY_UNIQUE_SYMBOL project_ARRAY_API
#include <numpy/arrayobject.h>

PyObject *project_ocl_error;

/** Docstring for this Python extension */
static const char project_module_doc[] = "This is a stub.";

/** Docstring for the @c project.ext.Context type */
static const char project_context_type_doc[] = "This is a stub.";

const char project_ocl_fmt_internal[] =
    "Internal OpenCL error occurred with code %s (%d)";

/** Methods available at the module level */
static PyMethodDef project_methods[] = {
    { NULL, NULL, 0, NULL }     /* sentinel value */
};

/** Module definition */
struct PyModuleDef project_module = {
    PyModuleDef_HEAD_INIT,
    "project.ext",         /* module name */
    project_module_doc,    /* module documentation */
    -1,                    /* size of per-interpreter state of the module */
    project_methods        /* methods table */
};

/** Module entry point */
PyMODINIT_FUNC PyInit_ext(void)
{
    PyObject *mod;

    mod = PyModule_Create(&project_module);
    if (!mod) return NULL;

    /* Define exceptions */
    project_ocl_error = PyErr_NewException("project.ext.OpenCLError", NULL, NULL);

    /* Definition of the Context type */
    project_context_type = (PyTypeObject) {
        .ob_base = PyVarObject_HEAD_INIT(NULL, 0)
        .tp_name = "project.ext.Context",
        .tp_doc = project_context_type_doc,
        .tp_basicsize = sizeof(project_context_object),
        .tp_itemsize = 0,
        .tp_flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE,
        .tp_new = project_context_new,
        .tp_init = (initproc) project_context_init,
        .tp_dealloc = (destructor) project_context_dealloc,
        .tp_methods = project_context_methods,
    };

    /* Attach the module components */
    if (PyModule_AddObject(mod, "OpenCLError", project_ocl_error) ||
        PyType_Ready(&project_context_type) ||
        PyModule_AddType(mod, &project_context_type))
    {
        Py_XDECREF(project_ocl_error);

        Py_DECREF(mod);
        return NULL;
    }

    import_array();
    import_pocky();

    return mod;
}

/* vim: set ft=c.doxygen: */
