cmake_minimum_required(VERSION 3.25.1)

project(lava_run)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3 -Wall")

set(SOURCE_FILES
	src/Animation.cpp
	src/Button.cpp
	src/Colision.cpp
	src/Entity.cpp
	src/Game.cpp
	src/Gamestate.cpp
	src/Generation.cpp
	src/LavaPit.cpp
	src/LavaWall.cpp
	src/Menu.cpp
	src/Object.cpp
	src/Obstacle.cpp
	src/Physics.cpp
	src/Platform.cpp
	src/Player.cpp
	src/Rock.cpp
	src/RockPlatform.cpp
	src/Spikes.cpp
)

set(HEADER_FILES
	include/Animation.hpp
	include/Button.hpp
	include/Colision.hpp
	include/Entity.hpp
	include/Game.hpp
	include/Gamestate.hpp
	include/Generation.hpp
	include/LavaPit.hpp
	include/LavaWall.hpp
	include/Menu.hpp
	include/Object.hpp
	include/Obstacle.hpp
	include/Physics.hpp
	include/Platform.hpp
	include/Player.hpp
	include/Rock.hpp
	include/RockPlatform.hpp
	include/Spikes.hpp
)

if(EMSCRIPTEN)
	set(CMAKE_EXECUTABLE_SUFFIX ".html")

	set(WEB_ASSETS
		background.png
		fall_platform.png
		howToBackground.png
		lavaPit.png
		lavaWall.png
		mainMenuBackground.png
		platform.png
		player_right.png
		playersheet.png
		spikes.png
		stone.png
		yoster.ttf
	)
	set(WEB_RES_DIR "${CMAKE_CURRENT_BINARY_DIR}/web_resources")
	file(MAKE_DIRECTORY "${WEB_RES_DIR}")
	foreach(ASSET ${WEB_ASSETS})
		configure_file("${CMAKE_CURRENT_SOURCE_DIR}/resources/${ASSET}"
			"${WEB_RES_DIR}/${ASSET}" COPYONLY)
	endforeach()

	add_executable(index main.cpp ${SOURCE_FILES} ${HEADER_FILES} web/sfml_wasm.cpp)
	target_include_directories(index PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/web/include)
	set_target_properties(index PROPERTIES LINK_FLAGS
		"--shell-file \"${CMAKE_CURRENT_SOURCE_DIR}/web/shell.html\" --embed-file \"${WEB_RES_DIR}@/resources\" -sWASM=0 -sSINGLE_FILE=1 -sDYNAMIC_EXECUTION=0 -sALLOW_MEMORY_GROWTH=1 -sEXIT_RUNTIME=0 -sNO_DISABLE_EXCEPTION_CATCHING -sMINIFY_HTML=0"
	)

	add_executable(program_wasm main.cpp ${SOURCE_FILES} ${HEADER_FILES} web/sfml_wasm.cpp)
	target_include_directories(program_wasm PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/web/include)
	set_target_properties(program_wasm PROPERTIES LINK_FLAGS
		"--shell-file \"${CMAKE_CURRENT_SOURCE_DIR}/web/shell.html\" --embed-file \"${WEB_RES_DIR}@/resources\" -sWASM=1 -sSINGLE_FILE=1 -sDYNAMIC_EXECUTION=0 -sALLOW_MEMORY_GROWTH=1 -sEXIT_RUNTIME=0 -sNO_DISABLE_EXCEPTION_CATCHING -sMINIFY_HTML=0"
	)
else()
	# Look for SFML (prefer modern CMake config targets, fall back to FindSFML.cmake)
	find_package(SFML 2 COMPONENTS system window graphics network audio QUIET CONFIG)
	if(TARGET sfml-graphics)
		set(GAME_SFML_LIBS sfml-graphics sfml-window sfml-system sfml-network sfml-audio)
	else()
		set(CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)
		find_package(SFML 2 REQUIRED COMPONENTS system window graphics network audio)
		include_directories(${SFML_INCLUDE_DIR})
		set(GAME_SFML_LIBS ${SFML_LIBRARIES} ${SFML_DEPENDENCIES})
	endif()

	# Add executable to the program
	add_executable(program main.cpp ${SOURCE_FILES} ${HEADER_FILES})
	target_link_libraries(program PRIVATE ${GAME_SFML_LIBS})

	# Catch2 (support both v3 Catch2WithMain and v2 Catch2)
	find_package(Catch2 3 QUIET)
	if(TARGET Catch2::Catch2WithMain)
		set(GAME_CATCH2_TARGET Catch2::Catch2WithMain)
	else()
		find_package(Catch2 REQUIRED)
		set(GAME_CATCH2_TARGET Catch2::Catch2)
	endif()

	# Define tests
	add_executable(test_runner
		tests/test_all.cpp
		${SOURCE_FILES}
	)

	target_link_libraries(test_runner PRIVATE ${GAME_CATCH2_TARGET} ${GAME_SFML_LIBS})

	# Configure CTest to run tests from the source root so ./resources paths resolve
	include(CTest)
	include(Catch)
	catch_discover_tests(test_runner WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
endif()
