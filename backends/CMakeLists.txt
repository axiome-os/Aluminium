# Backend subdirectories are added conditionally from the top-level CMakeLists.
# Each backend provides its own CMakeLists.txt that registers itself with
# al_backend_register() via a constructor or explicit init call.
