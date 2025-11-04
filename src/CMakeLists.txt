# Central include dir
set(PROJ_INC ${CMAKE_CURRENT_SOURCE_DIR}/../include)

add_library(logging STATIC
	logging/logging.cpp)
target_include_directories(logging PUBLIC ${PROJ_INC})
target_link_libraries(logging PUBLIC Qt6::Core)

add_library(config STATIC
	config/appconfig.cpp)
target_include_directories(config PUBLIC ${PROJ_INC})

# Only Core is needed for QFile/QJson/QVariant; remove unused Gui and Core5Compat
target_link_libraries(config PUBLIC Qt6::Core)

add_library(comm STATIC

	# Sources
	comm/icommunicationchannel.cpp
	comm/serialchannel.cpp
	comm/tcpchannel.cpp
	comm/canchannel.cpp
	comm/communicationfactory.cpp

	# Headers with Q_OBJECT (ensure AUTOMOC processes them)
	${PROJ_INC}/comm/icommunicationchannel.h
	${PROJ_INC}/comm/serialchannel.h
	${PROJ_INC}/comm/tcpchannel.h
	${PROJ_INC}/comm/canchannel.h
	${PROJ_INC}/comm/communicationfactory.h)
target_include_directories(comm PUBLIC ${PROJ_INC})
target_link_libraries(comm PUBLIC Qt6::Core Qt6::SerialPort Qt6::SerialBus Qt6::Network logging)

add_library(parser STATIC
	parser/simpledelimitedparser.cpp
	${PROJ_INC}/parser/idataparser.h
	${PROJ_INC}/parser/simpledelimitedparser_factory.h)
target_include_directories(parser PUBLIC ${PROJ_INC})
target_link_libraries(parser PUBLIC Qt6::Core logging)

add_library(visualization STATIC
	visualization/chartvisualizer.cpp
	${PROJ_INC}/visualization/idatasink.h
	${PROJ_INC}/visualization/chartvisualizer.h)
target_include_directories(visualization PUBLIC ${PROJ_INC})
target_link_libraries(visualization PUBLIC Qt6::Core Qt6::Charts logging)

add_library(service STATIC
	service/devicecontroller.cpp
	${PROJ_INC}/service/devicecontroller.h)
target_include_directories(service PUBLIC ${PROJ_INC})
target_link_libraries(service PUBLIC Qt6::Core comm parser visualization logging)

add_library(ui STATIC
	ui/mainwindow.cpp
	${PROJ_INC}/ui/mainwindow.h)
target_include_directories(ui PUBLIC ${PROJ_INC})
target_link_libraries(ui PUBLIC Qt6::Widgets service)

qt_add_executable(QtUpperComputer
	../main.cpp)

target_include_directories(QtUpperComputer PRIVATE ${PROJ_INC})
target_link_libraries(QtUpperComputer PRIVATE Qt6::Core Qt6::Widgets logging ui config)

set_target_properties(QtUpperComputer PROPERTIES WIN32_EXECUTABLE ON)

# Windows runtime deployment: copy required Qt DLLs beside the executable.
if(WIN32)
	find_program(WINDEPLOYQT_EXECUTABLE windeployqt)

	if(WINDEPLOYQT_EXECUTABLE)
		add_custom_command(TARGET QtUpperComputer POST_BUILD
			COMMAND "${WINDEPLOYQT_EXECUTABLE}" --no-translations --compiler-runtime "$<TARGET_FILE:QtUpperComputer>"
			COMMENT "Running windeployqt to bundle Qt runtime DLLs")
	else()
		message(STATUS "windeployqt not found in PATH - Qt DLLs must be supplied manually or add Qt bin dir to PATH")
	endif()
endif()