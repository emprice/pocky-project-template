import os
import glob
import pocky
import textwrap
import numpy as np
from setuptools import Extension, setup
from setuptools.command.sdist import sdist

project_name = 'project'
source_dir = f'src/{project_name}/ext'
header_dir = os.path.join(source_dir, 'include')
kernel_dir = os.path.join(source_dir, 'kernels')

def gen_kernel_paths():
    for kernel_input in glob.glob(os.path.join(kernel_dir, '*.cl')):
        kernel_name = os.path.splitext(os.path.basename(kernel_input))[0]
        yield kernel_name, kernel_input

kernel_paths = list(gen_kernel_paths())

def make_kernel_frag(kernel_name, kernel_content):
    '''Convert an OpenCL source file to a static C string'''
    kernel_content = kernel_content.replace('\\', '\\\\')
    kernel_content = kernel_content.replace('"', '\\"')
    return f'const char kernel_{kernel_name}[] = \n"' + \
        '\\n"\n"'.join(kernel_content.split('\n')) + '\\n";\n\n'

def make_kernel_agg(num_kernels, kernel_vars):
    return textwrap.dedent(f'''\
const cl_uint num_kernel_frags = {num_kernels};
const char *kernel_frags[] = {{ {kernel_vars} }};
''')

class GenerateKernelFragmentsCommand(sdist):
    def run(self):
        with open(os.path.join(header_dir, f'{project_name}_kernels.h'), 'w') as kernel_def:
            for kernel_name, kernel_input in kernel_paths:
                with open(kernel_input, 'r') as kernel_in:
                    kernel_content = kernel_in.read()
                    kernel_frag = make_kernel_frag(kernel_name, kernel_content)
                    kernel_def.write(kernel_frag)

            kernel_agg = make_kernel_agg(len(kernel_paths),
                kernel_vars=', '.join([f'kernel_{name}' for name, _ in kernel_paths]))
            kernel_def.write(kernel_agg)

        return super().run()

source_files = ['project.c', 'project_context.c', 'wrapper.c']
source_files = [os.path.join(source_dir, fname) for fname in source_files]

header_files = ['project.h', 'project_context.h']
header_files = [os.path.join(header_dir, fname) for fname in header_files]

ext_modules = [
    Extension(name=f'{project_name}.ext', sources=source_files, language='c',
        include_dirs=[header_dir, pocky.get_include(), np.get_include()],
        libraries=['OpenCL'], depends=header_files)
]

cmdclass = {
    'sdist': GenerateKernelFragmentsCommand,
}

setup(cmdclass=cmdclass, ext_modules=ext_modules)
