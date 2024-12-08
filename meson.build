project('IgorJSON', ['cpp', 'c'],
  version : '0.1',
  default_options : ['warning_level=3', 'cpp_std=c++14', 'default_library=shared'])

cc = meson.get_compiler('cpp')

incdir = include_directories('include')
igorincdir = include_directories('../XOPSupport/')

subdir('src')      # stores files to compile in 'jsonSources' variable
subdir('resource') # stores files to compile in 'igorResource' variable

libnames = ['version']
libraries = []
foreach ln : libnames
    libraries += cc.find_library(ln)
endforeach

igorlibdir = join_paths(meson.project_source_root(), '../XOPSupport')
igorSupportLibDir = join_paths(meson.project_source_root(), '../XOPSupport/VC')
igorlibs = [cc.find_library('Igor64', dirs:[igorlibdir]), cc.find_library('XOPSupport64', dirs:[igorSupportLibDir])]

library('IgorJSON-64',
        jsonSources, igorResource,
        include_directories: [incdir, igorincdir],
        dependencies : [libraries, igorlibs],
        name_suffix : 'xop',
        cpp_args : ['-DNOMINMAX'],
        install : true)
