foreach(dll IN LISTS RUNTIME_DLLS)
    file(COPY "${dll}" DESTINATION "${DESTINATION}")
endforeach()
