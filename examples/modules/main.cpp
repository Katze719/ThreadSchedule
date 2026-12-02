import std;
import threadschedule;

int
main()
{
  threadschedule::thread_pool pool(threadschedule::worker_count{ 4 });
  auto answer = pool.submit([value = std::make_unique<int>(42)] { return *value; });
  if (!answer)
    {
      std::cerr << answer.error().message() << '\n';
      return 1;
    }

  std::cout << answer->get() << '\n';
}
