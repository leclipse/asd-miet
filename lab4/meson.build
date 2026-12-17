project('asd-lab', 'c', default_options: ['c_std=c11', 'buildtype=release', 'warning_level=3'])
lab = executable('asd-lab-4', 'src/main.c')
test('correctness', lab, args: ['--check'])
