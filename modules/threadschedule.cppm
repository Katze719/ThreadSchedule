module;

#include <threadschedule/threadschedule.hpp>

export module threadschedule;

// Keep the definitions in the global module so imports and includes share the same types and symbols.
export namespace threadschedule
{
using ::threadschedule::auto_register_current_thread;
using ::threadschedule::bad_expected_access;
using ::threadschedule::build_mode;
using ::threadschedule::build_mode_string;
using ::threadschedule::cpu_id;
using ::threadschedule::current_build_mode;
using ::threadschedule::error_callback;
using ::threadschedule::expected;
using ::threadschedule::global_registry;
using ::threadschedule::global_registry_binding;
using ::threadschedule::is_runtime_build;
#if defined(__cpp_lib_jthread) && __cpp_lib_jthread >= 201911L
using ::threadschedule::jthread;
#endif
using ::threadschedule::nice_value;
using ::threadschedule::operator==;
using ::threadschedule::operator!=;
using ::threadschedule::pool_statistics;
using ::threadschedule::priority_level;
using ::threadschedule::realtime_priority;
using ::threadschedule::registered_thread;
using ::threadschedule::result;
using ::threadschedule::scheduled_pool;
using ::threadschedule::scheduled_pool_config;
using ::threadschedule::scheduled_task;
using ::threadschedule::scheduling_config;
using ::threadschedule::scheduling_intent;
using ::threadschedule::shutdown_policy;
using ::threadschedule::swap;
using ::threadschedule::task_error;
using ::threadschedule::thread;
using ::threadschedule::thread_affinity;
using ::threadschedule::thread_config;
using ::threadschedule::thread_id;
using ::threadschedule::thread_pool;
using ::threadschedule::thread_pool_config;
using ::threadschedule::thread_registry;
using ::threadschedule::thread_view;
using ::threadschedule::unexpect;
using ::threadschedule::unexpect_t;
using ::threadschedule::unexpected;
using ::threadschedule::worker_count;
using ::threadschedule::worker_registration;
} // namespace threadschedule

export namespace threadschedule::schedule
{
using ::threadschedule::schedule::background;
using ::threadschedule::schedule::interactive;
using ::threadschedule::schedule::low_latency;
using ::threadschedule::schedule::nice;
using ::threadschedule::schedule::normal;
using ::threadschedule::schedule::priority;
using ::threadschedule::schedule::realtime_fifo;
using ::threadschedule::schedule::realtime_rr;
} // namespace threadschedule::schedule

export namespace threadschedule::this_thread
{
using ::threadschedule::this_thread::configure;
using ::threadschedule::this_thread::get_affinity;
using ::threadschedule::this_thread::get_name;
using ::threadschedule::this_thread::get_nice;
using ::threadschedule::this_thread::get_priority;
using ::threadschedule::this_thread::set_affinity;
using ::threadschedule::this_thread::set_name;
using ::threadschedule::this_thread::set_nice;
using ::threadschedule::this_thread::set_priority;
} // namespace threadschedule::this_thread
