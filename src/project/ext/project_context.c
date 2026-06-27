#include "project.h"
#include "project_kernels.h"

#define NO_IMPORT_POCKY
#include "pocky_api.h"

PyTypeObject project_context_type;

PyObject *project_context_new(PyTypeObject *type, PyObject *args, PyObject *kwargs)
{
    project_context_object *self;

    if ((self = (project_context_object *) type->tp_alloc(type, 0)))
    {
        self->pocky = NULL;
        self->program = NULL;
    }

    return (PyObject *) self;
}

int project_context_init(project_context_object *context,
        PyObject *args, PyObject *kwargs)
{
    cl_int err;
    size_t idx;
    cl_kernel *kernels;
    cl_uint num_kernels;

    /* Expect a pocky Context object as the only argument */
    if (!PyArg_ParseTuple(args, "O!",
        pocky_api->context_type, &(context->pocky))) return -1;

    err = pocky_api->opencl_kernels_from_fragments(num_kernel_frags, kernel_frags,
        context->pocky->ctx, &(context->program), &num_kernels, &kernels);
    if (err != CL_SUCCESS) return -1;

    err = pocky_api->opencl_kernel_lookup_by_name(num_kernels, kernels,
        "some_kernel_name", &(context->kernels.some_kernel));
    if (err != CL_SUCCESS) return -1;
    clRetainKernel(context->kernels.some_kernel);

    /* Release any remaining kernel handles */
    for (idx = 0; idx < num_kernels; ++idx) clReleaseKernel(kernels[idx]);
    free(kernels);

    /* Make sure we retain a handle to pocky, even if it somehow
     * got garbage collected */
    Py_INCREF(context->pocky);

    return 0;       /* 0 indicates success for initproc */
}

void project_context_dealloc(project_context_object *self)
{
    /* Release all kernel handles */
    clReleaseKernel(self->kernels.some_kernel);

    /* Release other handles */
    clReleaseProgram(self->program);
    Py_TYPE(self)->tp_free((PyObject *) self);

    /* Release the handle to pocky */
    Py_DECREF(self->pocky);
}

PyMethodDef project_context_methods[] = {

    { "some_wrapper_name",
      (PyCFunction) some_wrapper_function,
      METH_VARARGS | METH_KEYWORDS,
      "This is a stub\n" },

    { NULL, NULL, 0, NULL }    /* sentinel */
};

/* vim: set ft=c.doxygen: */
