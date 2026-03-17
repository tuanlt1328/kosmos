cpp_enabled = True

if cpp_enabled:
    from physics.cpp import *
else:
    from physics.python import *