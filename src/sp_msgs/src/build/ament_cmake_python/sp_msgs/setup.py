from setuptools import find_packages
from setuptools import setup

setup(
    name='sp_msgs',
    version='1.0.0',
    packages=find_packages(
        include=('sp_msgs', 'sp_msgs.*')),
)
