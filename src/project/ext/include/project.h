/**
 * @file project.h
 * @brief Common definitions for the @c project Python extension
 */

#ifndef PROJECT_H
#define PROJECT_H

/** Standardizes the definition of @c size_t for Python extensions */
#define PY_SSIZE_T_CLEAN

#include <Python.h>

/** Exception object for OpenCL-specific errors */
extern PyObject *project_ocl_error;

extern const char project_ocl_fmt_internal[];

#include "pocky.h"
#include "project_context.h"

extern PyObject *some_wrapper_function(project_context_object *context,
    PyObject *args, PyObject *kwargs);

#endif      /* PROJECT_H */

/* vim: set ft=c.doxygen: */
