#ifndef PROJECT_CONTEXT_H
#define PROJECT_CONTEXT_H

/** Internal data for the @c project.ext.Context object */
typedef struct
{
#ifndef DOXYGEN_SHOULD_SKIP_THIS
    PyObject_HEAD
#endif  /* DOXYGEN_SHOULD_SKIP_THIS */
    pocky_context_object *pocky;
    cl_program program;             /**< OpenCL program handle */

    struct
    {
        cl_kernel some_kernel;
    }
    kernels;    /**< Named kernel handles */
}
project_context_object;

/** Python type object for the @c project.ext.Context object type */
extern PyTypeObject project_context_type;

/** Methods table for the @c project.ext.Context object type */
extern PyMethodDef project_context_methods[];

/**
 * @brief Allocates and initializes an empty @c project.ext.Context object
 * @param[in] type Type of object to allocate
 * @param[in] args Python arguments to be parsed
 * @param[in] kwargs Python keyword arguments to be parsed
 * @return A new @c project.ext.Context object
 */
extern PyObject *project_context_new(PyTypeObject *type,
        PyObject *args, PyObject *kwargs);

/**
 * @brief Initializes a @c project.ext.Context object
 * @param[in] context Allocated object to initialize
 * @param[in] args Python arguments to be parsed
 * @param[in] kwargs Python keyword arguments to be parsed
 * @return On success, 0; otherwise, -1
 */
extern int project_context_init(project_context_object *context,
        PyObject *args, PyObject *kwargs);

/**
 * @brief Deallocates a Python @c project.ext.Context object
 * @param[in] self Object to be deallocated
 */
extern void project_context_dealloc(project_context_object *self);

#endif      /* PROJECT_CONTEXT_H */

/* vim: set ft=c.doxygen: */
