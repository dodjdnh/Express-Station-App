$ErrorActionPreference = "Stop"

$outputDocx = "C:\Users\Kevin\Desktop\Express Station App 第一版设计方案.docx"
$tempRoot = Join-Path $env:TEMP ("express_station_docx_" + [guid]::NewGuid().ToString("N"))
$pkgRoot = Join-Path $tempRoot "pkg"

New-Item -ItemType Directory -Force -Path $pkgRoot | Out-Null
New-Item -ItemType Directory -Force -Path (Join-Path $pkgRoot "_rels") | Out-Null
New-Item -ItemType Directory -Force -Path (Join-Path $pkgRoot "word") | Out-Null
New-Item -ItemType Directory -Force -Path (Join-Path $pkgRoot "word\_rels") | Out-Null

function Write-Utf8NoBom {
    param(
        [string]$Path,
        [string]$Content
    )
    $utf8NoBom = New-Object System.Text.UTF8Encoding($false)
    [System.IO.File]::WriteAllText($Path, $Content, $utf8NoBom)
}

function Escape-Xml {
    param([string]$Text)
    if ($null -eq $Text) { return "" }
    return $Text.Replace("&", "&amp;").Replace("<", "&lt;").Replace(">", "&gt;")
}

function New-ParagraphXml {
    param(
        [string]$Text,
        [string]$Style = "",
        [bool]$Bold = $false
    )

    $escaped = Escape-Xml $Text
    $styleXml = ""
    if ($Style -ne "") {
        $styleXml = "<w:pStyle w:val=`"$Style`"/>"
    }
    $runProps = ""
    if ($Bold) {
        $runProps = "<w:rPr><w:b/></w:rPr>"
    }

    return "<w:p><w:pPr>$styleXml</w:pPr><w:r>$runProps<w:t xml:space=`"preserve`">$escaped</w:t></w:r></w:p>"
}

$paragraphs = @()
$paragraphs += New-ParagraphXml -Text "Express Station App 第一版设计方案" -Style "Title"
$paragraphs += New-ParagraphXml -Text "版本：V1.0"
$paragraphs += New-ParagraphXml -Text "文档定位：课程设计第一版方案说明，面向零基础 C++ 团队，强调可实现性、结构清晰度和演示效果。"

$paragraphs += New-ParagraphXml -Text "1. 项目目标" -Style "Heading1"
$paragraphs += New-ParagraphXml -Text "本项目拟实现一个校园快递驿站管理系统，采用 C++ 控制台程序形式，不引入 Web 框架、数据库和复杂 GUI 框架。第一版的目标是完成登录、包裹管理、状态流转、文件持久化和基础统计等核心能力，确保项目可以稳定演示。"
$paragraphs += New-ParagraphXml -Text "本项目的区分度不依赖重技术栈，而依赖清晰的模块设计、角色权限、状态机规则和较好的终端交互体验。"

$paragraphs += New-ParagraphXml -Text "2. 技术选型" -Style "Heading1"
$paragraphs += New-ParagraphXml -Text "2.1 开发语言与标准" -Style "Heading2"
$paragraphs += New-ParagraphXml -Text "采用 C++17。原因是标准库更完善，字符串、时间、容器和文件处理更顺手，同时对初学者相对友好。"
$paragraphs += New-ParagraphXml -Text "2.2 构建方式" -Style "Heading2"
$paragraphs += New-ParagraphXml -Text "第一阶段先使用 g++ 直接编译，不优先引入 CMake。原因是当前团队 C++ 基础薄弱，应先保证业务实现与代码可运行，再考虑构建规范化。"
$paragraphs += New-ParagraphXml -Text "参考编译命令：g++ -std=c++17 src/main.cpp src/model/Package.cpp src/model/User.cpp src/service/AuthService.cpp src/service/StationService.cpp src/storage/FileManager.cpp src/ui/Menu.cpp src/common/Utils.cpp -o ExpressStationApp"
$paragraphs += New-ParagraphXml -Text "2.3 核心技术栈" -Style "Heading2"
$paragraphs += New-ParagraphXml -Text "仅使用 C++ 标准库，包括 iostream、string、vector、map、fstream、sstream、algorithm、iomanip、ctime 或 chrono。"
$paragraphs += New-ParagraphXml -Text "2.4 数据存储方式" -Style "Heading2"
$paragraphs += New-ParagraphXml -Text "不使用数据库，采用本地文本文件持久化。程序启动时加载数据，关键操作后即时写回文件。"

$paragraphs += New-ParagraphXml -Text "3. 第一版功能范围" -Style "Heading1"
$paragraphs += New-ParagraphXml -Text "3.1 登录验证模块" -Style "Heading2"
$paragraphs += New-ParagraphXml -Text "系统启动后先进入登录界面。用户输入用户名和密码，系统从 users.txt 中读取账号信息并校验。登录成功后，根据角色进入不同菜单。"
$paragraphs += New-ParagraphXml -Text "第一版用户角色包括：admin、courier、student。"
$paragraphs += New-ParagraphXml -Text "3.2 角色分菜单" -Style "Heading2"
$paragraphs += New-ParagraphXml -Text "管理员可以查看全部包裹、查询包裹、处理异常件、查看统计和日志。"
$paragraphs += New-ParagraphXml -Text "快递员可以录入包裹、查询包裹、标记通知、查看今日入库情况。"
$paragraphs += New-ParagraphXml -Text "学生可以查询自己的包裹、根据取件码取件、查看取件记录。"
$paragraphs += New-ParagraphXml -Text "3.3 包裹入库" -Style "Heading2"
$paragraphs += New-ParagraphXml -Text "快递员录入单号、收件人、手机号、快递公司和货架位置。系统自动生成取件码和入库时间，并将状态初始化为 Stored。"
$paragraphs += New-ParagraphXml -Text "3.4 包裹查询" -Style "Heading2"
$paragraphs += New-ParagraphXml -Text "第一版支持按单号、手机号和收件人三种方式查询。管理员和快递员可以查看全部匹配结果，学生只能查询与自己绑定手机号相关的包裹。"
$paragraphs += New-ParagraphXml -Text "3.5 包裹取件" -Style "Heading2"
$paragraphs += New-ParagraphXml -Text "用户输入单号或手机号并提供取件码，系统完成校验后将包裹状态更新为 PickedUp，并记录操作日志。"
$paragraphs += New-ParagraphXml -Text "3.6 异常件处理" -Style "Heading2"
$paragraphs += New-ParagraphXml -Text "管理员可以将符合条件的包裹标记为 Lost 或 Returned，用于体现系统的业务完整性。"
$paragraphs += New-ParagraphXml -Text "3.7 统计信息" -Style "Heading2"
$paragraphs += New-ParagraphXml -Text "第一版统计包括包裹总数、已取件数、未取件数、异常件数和今日入库数。"
$paragraphs += New-ParagraphXml -Text "3.8 操作日志" -Style "Heading2"
$paragraphs += New-ParagraphXml -Text "记录登录、入库、取件、状态修改和异常处理等关键行为，便于演示系统过程和后续排查。"
$paragraphs += New-ParagraphXml -Text "3.9 终端 UI 美化" -Style "Heading2"
$paragraphs += New-ParagraphXml -Text "不使用重型 GUI 框架，采用终端风格 UI。通过 ANSI 颜色、文本边框、表格化输出和 Unicode 图标，做出类似现代终端工具的简洁界面。"

$paragraphs += New-ParagraphXml -Text "4. 项目目录设计" -Style "Heading1"
$paragraphs += New-ParagraphXml -Text "建议目录结构如下："
$paragraphs += New-ParagraphXml -Text "src/"
$paragraphs += New-ParagraphXml -Text "  main.cpp"
$paragraphs += New-ParagraphXml -Text "  model/ Package.h Package.cpp User.h User.cpp Enums.h"
$paragraphs += New-ParagraphXml -Text "  service/ AuthService.h AuthService.cpp StationService.h StationService.cpp"
$paragraphs += New-ParagraphXml -Text "  storage/ FileManager.h FileManager.cpp"
$paragraphs += New-ParagraphXml -Text "  ui/ Menu.h Menu.cpp"
$paragraphs += New-ParagraphXml -Text "  common/ Utils.h Utils.cpp Constants.h"
$paragraphs += New-ParagraphXml -Text "data/"
$paragraphs += New-ParagraphXml -Text "  users.txt packages.txt logs.txt"
$paragraphs += New-ParagraphXml -Text "目录分层的目标是把实体、业务、持久化和交互解耦，避免全部逻辑堆到 main.cpp 中。"

$paragraphs += New-ParagraphXml -Text "5. 核心类设计" -Style "Heading1"
$paragraphs += New-ParagraphXml -Text "5.1 Package 类" -Style "Heading2"
$paragraphs += New-ParagraphXml -Text "字段建议包括：id、receiverName、phone、company、pickupCode、status、location、arrivalTime。"
$paragraphs += New-ParagraphXml -Text "职责：表示单个包裹对象，封装包裹基础数据与状态读取接口。"
$paragraphs += New-ParagraphXml -Text "5.2 User 类" -Style "Heading2"
$paragraphs += New-ParagraphXml -Text "字段建议包括：username、password、role、status、phone。"
$paragraphs += New-ParagraphXml -Text "职责：表示系统用户，用于登录校验和权限控制。"
$paragraphs += New-ParagraphXml -Text "5.3 AuthService 类" -Style "Heading2"
$paragraphs += New-ParagraphXml -Text "职责：完成账号密码验证、角色识别、登录结果返回和登录日志记录。"
$paragraphs += New-ParagraphXml -Text "5.4 StationService 类" -Style "Heading2"
$paragraphs += New-ParagraphXml -Text "职责：处理包裹入库、查询、取件、状态变更、异常件管理和统计，是系统的核心业务层。"
$paragraphs += New-ParagraphXml -Text "5.5 FileManager 类" -Style "Heading2"
$paragraphs += New-ParagraphXml -Text "职责：统一管理 users.txt、packages.txt、logs.txt 的读取、写入和追加操作，避免业务层直接处理文件格式细节。"
$paragraphs += New-ParagraphXml -Text "5.6 Menu 类" -Style "Heading2"
$paragraphs += New-ParagraphXml -Text "职责：负责终端菜单显示、用户输入收集、功能跳转和结果展示。"
$paragraphs += New-ParagraphXml -Text "5.7 Utils 类" -Style "Heading2"
$paragraphs += New-ParagraphXml -Text "职责：提供时间格式化、字符串分割、取件码生成、界面辅助输出等通用能力。"

$paragraphs += New-ParagraphXml -Text "6. 状态机设计" -Style "Heading1"
$paragraphs += New-ParagraphXml -Text "第一版建议采用以下包裹状态：Stored、Notified、PickedUp、Lost、Returned。"
$paragraphs += New-ParagraphXml -Text "建议状态流转规则如下："
$paragraphs += New-ParagraphXml -Text "Stored -> Notified"
$paragraphs += New-ParagraphXml -Text "Stored -> PickedUp"
$paragraphs += New-ParagraphXml -Text "Stored -> Lost"
$paragraphs += New-ParagraphXml -Text "Stored -> Returned"
$paragraphs += New-ParagraphXml -Text "Notified -> PickedUp"
$paragraphs += New-ParagraphXml -Text "Notified -> Lost"
$paragraphs += New-ParagraphXml -Text "Notified -> Returned"
$paragraphs += New-ParagraphXml -Text "PickedUp、Lost、Returned 视为终态，不允许再回退。"
$paragraphs += New-ParagraphXml -Text "状态机应由 StationService 统一控制，UI 层不能直接修改状态。这样可以保证业务规则集中、可维护，也能作为课程设计中的亮点。"

$paragraphs += New-ParagraphXml -Text "7. 文件格式设计" -Style "Heading1"
$paragraphs += New-ParagraphXml -Text "users.txt 示例：admin|123456|admin|active|13800000000"
$paragraphs += New-ParagraphXml -Text "packages.txt 示例：PK0001|张三|13800000000|YTO|A-03|8265|Stored|2026-05-08 15:30"
$paragraphs += New-ParagraphXml -Text "logs.txt 示例：2026-05-08 15:40|admin|LOGIN|success"
$paragraphs += New-ParagraphXml -Text "字段之间采用竖线分隔，优点是读取实现简单、格式直观、便于课程展示。"

$paragraphs += New-ParagraphXml -Text "8. 终端 UI 设计思路" -Style "Heading1"
$paragraphs += New-ParagraphXml -Text "界面风格采用简洁终端风格，参考现代命令行工具，但避免引入复杂图形依赖。"
$paragraphs += New-ParagraphXml -Text "建议包含以下设计元素："
$paragraphs += New-ParagraphXml -Text "登录页标题和系统标识。"
$paragraphs += New-ParagraphXml -Text "彩色分区标题，如系统头部、菜单区、结果区和提示区。"
$paragraphs += New-ParagraphXml -Text "图标辅助识别，如登录、查询、包裹、用户、告警、成功等。"
$paragraphs += New-ParagraphXml -Text "统一宽度的表格输出，使查询结果和统计信息更像产品化系统。"
$paragraphs += New-ParagraphXml -Text "如果 Windows 终端对 Unicode 图标支持一般，可以准备 ASCII 兼容版本作为兜底。"

$paragraphs += New-ParagraphXml -Text "9. 开发顺序建议" -Style "Heading1"
$paragraphs += New-ParagraphXml -Text "第一步：完成 Enums、User、Package 等基础模型。"
$paragraphs += New-ParagraphXml -Text "第二步：实现 FileManager，先解决文件加载与保存。"
$paragraphs += New-ParagraphXml -Text "第三步：实现 AuthService，先让系统能登录。"
$paragraphs += New-ParagraphXml -Text "第四步：实现 StationService，打通包裹的核心业务流程。"
$paragraphs += New-ParagraphXml -Text "第五步：实现 Menu，串联登录后各角色界面。"
$paragraphs += New-ParagraphXml -Text "第六步：补终端美化、日志展示和统计输出。"
$paragraphs += New-ParagraphXml -Text "这个顺序的优点是先稳住底层数据与业务，再叠加交互表现，出错时更容易排查。"

$paragraphs += New-ParagraphXml -Text "10. 第一版验收标准" -Style "Heading1"
$paragraphs += New-ParagraphXml -Text "1. 程序可以正常编译运行。"
$paragraphs += New-ParagraphXml -Text "2. 用户可以登录并进入不同角色菜单。"
$paragraphs += New-ParagraphXml -Text "3. 快递员可以录入包裹并保存到文件。"
$paragraphs += New-ParagraphXml -Text "4. 用户可以查询包裹并完成取件。"
$paragraphs += New-ParagraphXml -Text "5. 管理员可以处理异常件并查看统计信息。"
$paragraphs += New-ParagraphXml -Text "6. 程序重启后数据仍然存在。"
$paragraphs += New-ParagraphXml -Text "7. 终端界面具有一定的层次感和可读性。"

$paragraphs += New-ParagraphXml -Text "11. 总结" -Style "Heading1"
$paragraphs += New-ParagraphXml -Text "第一版方案的核心原则是：技术栈轻、结构清晰、业务闭环完整、演示效果明显。该方案既适合零基础 C++ 团队落地，也能体现较好的工程设计意识，为后续加入更复杂的 UI 或构建工具打下基础。"

$documentXml = @"
<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<w:document xmlns:wpc="http://schemas.microsoft.com/office/word/2010/wordprocessingCanvas"
 xmlns:mc="http://schemas.openxmlformats.org/markup-compatibility/2006"
 xmlns:o="urn:schemas-microsoft-com:office:office"
 xmlns:r="http://schemas.openxmlformats.org/officeDocument/2006/relationships"
 xmlns:m="http://schemas.openxmlformats.org/officeDocument/2006/math"
 xmlns:v="urn:schemas-microsoft-com:vml"
 xmlns:wp14="http://schemas.microsoft.com/office/word/2010/wordprocessingDrawing"
 xmlns:wp="http://schemas.openxmlformats.org/drawingml/2006/wordprocessingDrawing"
 xmlns:w10="urn:schemas-microsoft-com:office:word"
 xmlns:w="http://schemas.openxmlformats.org/wordprocessingml/2006/main"
 xmlns:w14="http://schemas.microsoft.com/office/word/2010/wordml"
 xmlns:wpg="http://schemas.microsoft.com/office/word/2010/wordprocessingGroup"
 xmlns:wpi="http://schemas.microsoft.com/office/word/2010/wordprocessingInk"
 xmlns:wne="http://schemas.microsoft.com/office/2006/wordml"
 xmlns:wps="http://schemas.microsoft.com/office/word/2010/wordprocessingShape"
 mc:Ignorable="w14 wp14">
  <w:body>
    $($paragraphs -join "`r`n    ")
    <w:sectPr>
      <w:pgSz w:w="11906" w:h="16838"/>
      <w:pgMar w:top="1440" w:right="1440" w:bottom="1440" w:left="1440" w:header="708" w:footer="708" w:gutter="0"/>
      <w:cols w:space="708"/>
      <w:docGrid w:linePitch="360"/>
    </w:sectPr>
  </w:body>
</w:document>
"@

$stylesXml = @"
<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<w:styles xmlns:w="http://schemas.openxmlformats.org/wordprocessingml/2006/main">
  <w:style w:type="paragraph" w:default="1" w:styleId="Normal">
    <w:name w:val="Normal"/>
    <w:qFormat/>
    <w:rPr>
      <w:rFonts w:ascii="Calibri" w:eastAsia="Microsoft YaHei" w:hAnsi="Calibri" w:cs="Calibri"/>
      <w:sz w:val="22"/>
      <w:szCs w:val="22"/>
    </w:rPr>
  </w:style>
  <w:style w:type="paragraph" w:styleId="Title">
    <w:name w:val="Title"/>
    <w:basedOn w:val="Normal"/>
    <w:next w:val="Normal"/>
    <w:uiPriority w:val="10"/>
    <w:qFormat/>
    <w:pPr>
      <w:jc w:val="center"/>
      <w:spacing w:after="240"/>
    </w:pPr>
    <w:rPr>
      <w:rFonts w:ascii="Calibri" w:eastAsia="Microsoft YaHei" w:hAnsi="Calibri" w:cs="Calibri"/>
      <w:b/>
      <w:sz w:val="32"/>
      <w:szCs w:val="32"/>
    </w:rPr>
  </w:style>
  <w:style w:type="paragraph" w:styleId="Heading1">
    <w:name w:val="heading 1"/>
    <w:basedOn w:val="Normal"/>
    <w:next w:val="Normal"/>
    <w:uiPriority w:val="9"/>
    <w:qFormat/>
    <w:pPr>
      <w:spacing w:before="240" w:after="120"/>
    </w:pPr>
    <w:rPr>
      <w:rFonts w:ascii="Calibri" w:eastAsia="Microsoft YaHei" w:hAnsi="Calibri" w:cs="Calibri"/>
      <w:b/>
      <w:sz w:val="28"/>
      <w:szCs w:val="28"/>
    </w:rPr>
  </w:style>
  <w:style w:type="paragraph" w:styleId="Heading2">
    <w:name w:val="heading 2"/>
    <w:basedOn w:val="Normal"/>
    <w:next w:val="Normal"/>
    <w:uiPriority w:val="9"/>
    <w:qFormat/>
    <w:pPr>
      <w:spacing w:before="160" w:after="80"/>
    </w:pPr>
    <w:rPr>
      <w:rFonts w:ascii="Calibri" w:eastAsia="Microsoft YaHei" w:hAnsi="Calibri" w:cs="Calibri"/>
      <w:b/>
      <w:sz w:val="24"/>
      <w:szCs w:val="24"/>
    </w:rPr>
  </w:style>
</w:styles>
"@

$contentTypesXml = @"
<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<Types xmlns="http://schemas.openxmlformats.org/package/2006/content-types">
  <Default Extension="rels" ContentType="application/vnd.openxmlformats-package.relationships+xml"/>
  <Default Extension="xml" ContentType="application/xml"/>
  <Override PartName="/word/document.xml" ContentType="application/vnd.openxmlformats-officedocument.wordprocessingml.document.main+xml"/>
  <Override PartName="/word/styles.xml" ContentType="application/vnd.openxmlformats-officedocument.wordprocessingml.styles+xml"/>
</Types>
"@

$relsXml = @"
<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships">
  <Relationship Id="rId1" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/officeDocument" Target="word/document.xml"/>
</Relationships>
"@

$documentRelsXml = @"
<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships"/>
"@

Write-Utf8NoBom -Path (Join-Path $pkgRoot "[Content_Types].xml") -Content $contentTypesXml
Write-Utf8NoBom -Path (Join-Path $pkgRoot "_rels\.rels") -Content $relsXml
Write-Utf8NoBom -Path (Join-Path $pkgRoot "word\document.xml") -Content $documentXml
Write-Utf8NoBom -Path (Join-Path $pkgRoot "word\styles.xml") -Content $stylesXml
Write-Utf8NoBom -Path (Join-Path $pkgRoot "word\_rels\document.xml.rels") -Content $documentRelsXml

$zipPath = Join-Path $tempRoot "express-station-design.zip"
if (Test-Path $zipPath) {
    Remove-Item -LiteralPath $zipPath -Force
}
if (Test-Path $outputDocx) {
    Remove-Item -LiteralPath $outputDocx -Force
}

Compress-Archive -Path (Join-Path $pkgRoot "*") -DestinationPath $zipPath -Force
Move-Item -LiteralPath $zipPath -Destination $outputDocx

Write-Output "DOCX_CREATED=$outputDocx"
