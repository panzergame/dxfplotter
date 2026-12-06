file(READ ${IN} content)
string(REGEX REPLACE "#include [^\n]*\n" "" content "${content}")
file(WRITE ${OUT} "${content}")
