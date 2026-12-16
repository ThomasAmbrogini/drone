#pragma once

namespace coco {

using callback_type = void(*)(char* arguments);

void terminal_init(void);
void terminal_task(void);

int terminal_add(const char* FunctionName, callback_type Function);

} // namespace coco

