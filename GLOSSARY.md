# C_STL

A header-only C99 library of generic containers and algorithms that aims for the ease of use of the C++ STL, while leaving memory lifetime explicitly in the user's hands.

## Language

**Datatype**:
The tag, chosen when a container is initialised, that fixes what kind of Element the container holds for its whole life.
_Avoid_: type, element type, val_type

**Element**:
One value stored in a container. The container holds its own copy of the bytes it was given, never the caller's original.
_Avoid_: item, entry, node, value (except for the value half of a map pair)

**Status code**:
The `CSTL_*` result a fallible operation reports to say whether it succeeded and, if not, why.
_Avoid_: error code, return value, error
