import threadschedule;

namespace module_test
{

auto
registry_from_import() -> threadschedule::thread_registry&
{
  return threadschedule::global_registry();
}

auto
registered_count_from_import(threadschedule::thread_registry const& registry) -> decltype(registry.count())
{
  return registry.count();
}

} // namespace module_test
