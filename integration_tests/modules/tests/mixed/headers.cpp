#include <threadschedule/threadschedule.hpp>

namespace module_test
{

auto
registry_from_headers() -> threadschedule::thread_registry&
{
  return threadschedule::global_registry();
}

auto
header_build_mode() -> threadschedule::build_mode
{
  return threadschedule::current_build_mode();
}

auto
submit_from_headers(threadschedule::thread_pool& pool, threadschedule::result<int> value) -> threadschedule::result<int>
{
  if (!value)
    return threadschedule::unexpected(value.error());

  auto answer = pool.submit([value = *value] { return value + 1; });
  if (!answer)
    return threadschedule::unexpected(answer.error());
  return answer->get();
}

} // namespace module_test
