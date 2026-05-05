from setuptools import setup, Extension
from Cython.Build import cythonize

extensions = [
    Extension(
        name="interpreter",
        sources=["interpreter.pyx"],
        include_dirs=["."],             
        extra_compile_args=["-O3"],        
    )
]

setup(
    name="interpreter",
    version="0.1.0",
    author="karan",
    description="interpreter of deez64",
    ext_modules=cythonize(extensions, language_level=3),
)
