from setuptools import setup

package_name = 'py03_tf_broadcaster'

setup(
    name=package_name,
    version='0.0.0',
    packages=[package_name],
    data_files=[
        ('share/ament_index/resource_index/packages',
            ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='ciao',
    maintainer_email='ciao@todo.todo',
    description='TODO: Package description',
    license='TODO: License declaration',
    tests_require=['pytest'],
    entry_points={
        'console_scripts': [
            'demo01_static_tf_broadcaster_py = py03_tf_broadcaster.demo01_static_tf_broadcaster_py:main',
            'demo02_synamic_tf_broadcaster_py = py03_tf_broadcaster.demo02_synamic_tf_broadcaster_py:main',
            'demo03_point_tf_broadcaster_py = py03_tf_broadcaster.demo03_point_broadcaster_py:main'
        ],
    },
)
