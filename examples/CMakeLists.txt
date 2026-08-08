#==============================================================================
# Copyright (c) 2026 Ajeet Singh Yadav. All rights reserved.
# Licensed under the Apache License, Version 2.0 (the "License")
#==============================================================================

if(NOT TARGET vnerobot)
    return()
endif()

add_subdirectory(01_hello_robot)
add_subdirectory(02_fk_viewer)
add_subdirectory(03_episode_replay)
