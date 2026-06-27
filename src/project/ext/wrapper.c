#include "project.h"

#define NO_IMPORT_POCKY
#include "pocky_api.h"

#define NO_IMPORT_ARRAY
#define PY_ARRAY_UNIQUE_SYMBOL project_ARRAY_API
#include <numpy/arrayobject.h>

PyObject *some_wrapper_function(project_context_object *context,
    PyObject *args, PyObject *kwargs)
{
    char *keys[] = { NULL };

    if (!PyArg_ParseTupleAndKeywords(args, kwargs, "|", keys)) return NULL;
    return Py_None;
}

/* vim: set ft=c.doxygen: */
