# Integration tests

The registry projects validate the supported C++17 integration models across
real shared libraries.

## `runtime_single`

The application and two DSOs link `ThreadSchedule::Runtime` and observe one
process-wide registry. All components must use the same supported compiler,
standard-library ABI, architecture, runtime-library mode, and ThreadSchedule headers.

## `app_injection`

An application-owned `thread_registry` is installed with a scoped
`global_registry_binding` before worker threads start. This is appropriate when
the application controls every linked image and their C++ ABI is compatible.

## `composite_merge`

Each library owns a registry and the application combines their snapshots with
`advanced::composite_thread_registry`. Ownership remains with the libraries.

Each registry scenario is a standalone CMake project. Install ThreadSchedule
to a test prefix, configure the chosen project with `CMAKE_PREFIX_PATH`, then
build and run CTest.

## `modules`

This standalone mcpp package builds three C++26 translation units using
headers, `import threadschedule`, and both `import std` and
`import threadschedule`. It passes core objects across them and checks registry
identity. Run `mcpp test` from the directory in header-only registry mode, and
`mcpp test --features runtime` for the shared registry. See the
[mcpp development guide](../docs/MCPP.md) for toolchain details.
