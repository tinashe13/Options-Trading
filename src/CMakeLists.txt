add_library(core INTERFACE)
target_link_libraries(core INTERFACE options_interface)
target_include_directories(core INTERFACE ${CMAKE_SOURCE_DIR}/src)

add_library(util INTERFACE)
target_link_libraries(util INTERFACE options_interface)
target_include_directories(util INTERFACE ${CMAKE_SOURCE_DIR}/src)

add_library(bus INTERFACE)
target_link_libraries(bus INTERFACE options_interface core)
target_include_directories(bus INTERFACE ${CMAKE_SOURCE_DIR}/src)

add_library(pricing STATIC
  pricing/black_scholes/BlackScholes.hpp
  pricing/black_scholes/BlackScholes.cpp
  pricing/monte_carlo/MonteCarlo.hpp
  pricing/monte_carlo/MonteCarlo.cpp
  pricing/binomial/Binomial.hpp
  pricing/binomial/Binomial.cpp
  pricing/EngineRegistry.hpp
  pricing/EngineRegistry.cpp
)
target_link_libraries(pricing PUBLIC options_interface core)
target_include_directories(pricing PUBLIC ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/include)
enable_default_warnings(pricing)

add_library(md STATIC
  md/Messages.hpp
  md/FeedAdapter.hpp
  md/BookBuilder.hpp
  md/BookBuilder.cpp
)
target_link_libraries(md PUBLIC options_interface core bus)
target_include_directories(md PUBLIC ${CMAKE_SOURCE_DIR}/src)
enable_default_warnings(md)

add_library(strategy STATIC
  strategy/Ranking.hpp
  strategy/Ranking.cpp
)
target_link_libraries(strategy PUBLIC options_interface core pricing)
target_include_directories(strategy PUBLIC ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/include)
enable_default_warnings(strategy)

add_library(exec STATIC
  exec/ExecutionSim.hpp
  exec/ExecutionSim.cpp
)
target_link_libraries(exec PUBLIC options_interface core)
target_include_directories(exec PUBLIC ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/include)
enable_default_warnings(exec)

add_library(llm STATIC
  llm/InsightsService.hpp
  llm/InsightsService.cpp
)
target_link_libraries(llm PUBLIC options_interface core util)
target_include_directories(llm PUBLIC ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/include)
enable_default_warnings(llm)

add_executable(traderd apps/traderd/main.cpp)
target_sources(traderd PRIVATE apps/traderd/http_server.hpp)
target_link_libraries(traderd PRIVATE options_interface core util bus md pricing strategy exec llm)
if (WIN32)
  target_link_libraries(traderd PRIVATE ws2_32 winhttp)
endif()
enable_default_warnings(traderd)

add_executable(replayer apps/replayer/main.cpp)
target_link_libraries(replayer PRIVATE options_interface core util bus md pricing)
enable_default_warnings(replayer)


