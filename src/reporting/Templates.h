#pragma once
#include <string>

namespace glimmy {

inline const std::string errorTemplate = R"ERR(
  {{red}}▌{{reset}} {{bold}}Error {{index}}{{reset}} {{gray}}·{{reset}} {{cyan}}{{file}}{{reset}}

{{pad}} {{gray}}╭─{{reset}} {{cyan}}{{file}}{{reset}}{{gray}}:{{reset}}{{yellow}}{{line}}:{{column}}{{reset}}
{{pad}} {{gray}}│{{reset}}
{{pad}} {{gray}}│{{reset}}  {{bold}}{{title}}{{reset}}
{{pad}} {{gray}}│{{reset}}
{{gray}}{{line}} │{{reset}}  {{source}}
{{pad}} {{gray}}│{{reset}}  {{red}}{{caret}}{{reset}} {{red}}{{message}}{{reset}}
{{pad}} {{gray}}│{{reset}}
{{pad}} {{gray}}├─{{reset}} {{magenta}}Traceback{{reset}}
{{trace}}
{{pad}} {{gray}}│{{reset}}
{{pad}} {{gray}}╰─{{reset}} {{hint_line}}
)ERR";

}  // namespace glimmy
