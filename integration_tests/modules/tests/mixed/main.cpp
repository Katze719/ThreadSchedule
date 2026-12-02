import std;
import threadschedule;

namespace module_test
{
auto registry_from_headers() -> threadschedule::thread_registry&;
auto registry_from_import() -> threadschedule::thread_registry&;
auto header_build_mode() -> threadschedule::build_mode;
auto registered_count_from_import(threadschedule::thread_registry const&) -> std::size_t;
auto submit_from_headers(threadschedule::thread_pool&, threadschedule::result<int>) -> threadschedule::result<int>;
} // namespace module_test

int
main()
{
  using namespace threadschedule;
  using namespace module_test;

  static_assert(schedule::normal().intent() == scheduling_intent::normal);
  static_assert(std::same_as<decltype(this_thread::get_name()), result<std::string>>);

#if defined(THREADSCHEDULE_RUNTIME)
  constexpr auto mode = build_mode::runtime;
#else
  constexpr auto mode = build_mode::header_only;
#endif
  auto& registry = global_registry();
  if (current_build_mode() != mode || header_build_mode() != mode || &registry != &registry_from_headers()
      || &registry != &registry_from_import())
    return 1;

  thread_registry custom;
  global_registry_binding binding(custom);
  {
    auto_register_current_thread registration("module-test", "integration");
    auto snapshot = registry_from_headers().snapshot();
    if (!snapshot || snapshot->size() != 1 || snapshot->front().component != "integration"
        || registered_count_from_import(custom) != 1)
      return 2;

    std::unordered_map<thread_id, std::string> by_id;
    auto const& entry = snapshot->front();
    by_id.emplace(entry.id, entry.name);
    if (by_id.at(entry.id) != "module-test")
      return 3;
  }
  if (registered_count_from_import(custom) != 0)
    return 4;

  thread_pool pool(worker_count{ 1 });
  if (submit_from_headers(pool, 41) != 42)
    return 5;
  auto const error = std::make_error_code(std::errc::invalid_argument);
  auto failed = submit_from_headers(pool, unexpected(error));
  if (failed || failed.error() != error)
    return 6;

  std::expected<int, std::error_code> converted = submit_from_headers(pool, 41);
  if (!converted || *converted != 42)
    return 7;

  std::promise<bool> stopped;
  auto future = stopped.get_future();
  jthread worker([&stopped](std::stop_token token) { stopped.set_value(token.stop_possible()); });
  if (!worker.join() || !future.get())
    return 8;

  std::promise<void> fired;
  auto completion = fired.get_future();
  scheduled_pool_config config;
  config.set_worker_count(worker_count{ 1 });
  scheduled_pool scheduler(std::move(config));
  auto task = scheduler.schedule_after(std::chrono::milliseconds{ 0 }, [&fired] { fired.set_value(); });
  return task && completion.wait_for(std::chrono::seconds{ 5 }) == std::future_status::ready ? 0 : 9;
}
