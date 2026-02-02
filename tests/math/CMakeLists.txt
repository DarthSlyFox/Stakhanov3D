if(STAKHANOV3D_BUILD_TESTS)
    # Создаем отдельные исполняемые файлы для каждого теста
    add_executable(vector_tests VectorTests.cpp)
    add_executable(matrix_tests MatrixTests.cpp)
    add_executable(quaternion_tests QuaternionTests.cpp)
    add_executable(numerical_tests NumericalTests.cpp)
    
    # Линкуем с математической библиотекой
    target_link_libraries(vector_tests stakhanov3d_math)
    target_link_libraries(matrix_tests stakhanov3d_math)
    target_link_libraries(quaternion_tests stakhanov3d_math)
    target_link_libraries(numerical_tests stakhanov3d_math)
    
    # Настройка инклюдов
    target_include_directories(vector_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../..)
    target_include_directories(matrix_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../..)
    target_include_directories(quaternion_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../..)
    target_include_directories(numerical_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../..)
    
    # Добавляем тесты в CTest
    add_test(NAME vector_tests COMMAND vector_tests)
    add_test(NAME matrix_tests COMMAND matrix_tests)
    add_test(NAME quaternion_tests COMMAND quaternion_tests)
    add_test(NAME numerical_tests COMMAND numerical_tests)
endif()