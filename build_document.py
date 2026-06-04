from pathlib import Path
import subprocess
import textwrap

from docx import Document
from docx.enum.section import WD_SECTION
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.oxml import OxmlElement
from docx.oxml.ns import qn
from docx.shared import Inches, Pt, RGBColor
from PIL import Image, ImageDraw, ImageFont


ROOT = Path(__file__).resolve().parent
TEMPLATE = ROOT / "1772638882314-作业模板-2026-学生成绩管理系统.docx"
OUTPUT = ROOT / "学生成绩管理系统项目拓展-完成版.docx"
SCREEN_DIR = ROOT / "run_screenshots"
EXE = ROOT / "score_system.exe"


def run_program(input_text):
    result = subprocess.run(
        [str(EXE)],
        input=input_text,
        capture_output=True,
        text=True,
        encoding="utf-8",
        errors="replace",
        cwd=ROOT,
        check=False,
    )
    return result.stdout


def make_console_image(text, filename, title):
    SCREEN_DIR.mkdir(exist_ok=True)
    font_candidates = [
        Path("C:/Windows/Fonts/consola.ttf"),
        Path("C:/Windows/Fonts/cour.ttf"),
    ]
    font_path = next((p for p in font_candidates if p.exists()), None)
    font = ImageFont.truetype(str(font_path), 18) if font_path else ImageFont.load_default()
    title_font = ImageFont.truetype(str(font_path), 22) if font_path else font

    lines = []
    for raw_line in text.strip().splitlines():
        line = raw_line.rstrip()
        if len(line) > 94:
            lines.extend(textwrap.wrap(line, width=94, replace_whitespace=False))
        else:
            lines.append(line)
    lines = lines[:42]

    width = 1300
    line_height = 25
    height = 78 + max(12, len(lines)) * line_height + 35
    image = Image.new("RGB", (width, height), (22, 24, 28))
    draw = ImageDraw.Draw(image)
    draw.rectangle((0, 0, width, 52), fill=(45, 49, 57))
    draw.text((24, 15), title, font=title_font, fill=(245, 245, 245))

    y = 72
    for line in lines:
        draw.text((26, y), line, font=font, fill=(230, 238, 246))
        y += line_height

    out = SCREEN_DIR / filename
    image.save(out)
    return out


def clear_document(doc):
    body = doc._body._element
    for child in list(body):
        if child.tag != qn("w:sectPr"):
            body.remove(child)


def set_cell_shading(cell, fill):
    tc_pr = cell._tc.get_or_add_tcPr()
    shading = OxmlElement("w:shd")
    shading.set(qn("w:fill"), fill)
    tc_pr.append(shading)


def set_cell_text(cell, text, bold=False):
    paragraph = cell.paragraphs[0]
    paragraph.text = ""
    run = paragraph.add_run(text)
    run.bold = bold
    run.font.name = "Calibri"
    run.font.size = Pt(10)
    run._element.rPr.rFonts.set(qn("w:eastAsia"), "SimSun")


def add_heading(doc, text, level=1):
    paragraph = doc.add_heading(text, level=level)
    for run in paragraph.runs:
        run.font.name = "Calibri"
        run._element.rPr.rFonts.set(qn("w:eastAsia"), "SimHei")
        run.font.color.rgb = RGBColor(46, 116, 181)
    return paragraph


def add_body(doc, text):
    paragraph = doc.add_paragraph()
    paragraph.paragraph_format.space_after = Pt(6)
    paragraph.paragraph_format.line_spacing = 1.1
    run = paragraph.add_run(text)
    run.font.name = "Calibri"
    run._element.rPr.rFonts.set(qn("w:eastAsia"), "SimSun")
    run.font.size = Pt(11)
    return paragraph


def add_bullet(doc, text):
    paragraph = doc.add_paragraph()
    paragraph.paragraph_format.space_after = Pt(4)
    paragraph.paragraph_format.left_indent = Inches(0.25)
    run = paragraph.add_run("- " + text)
    run.font.name = "Calibri"
    run._element.rPr.rFonts.set(qn("w:eastAsia"), "SimSun")
    run.font.size = Pt(11)
    return paragraph


def add_code_block(doc, title, code):
    add_heading(doc, title, level=2)
    for line in code.splitlines():
        paragraph = doc.add_paragraph()
        paragraph.paragraph_format.space_after = Pt(0)
        paragraph.paragraph_format.line_spacing = 1.0
        run = paragraph.add_run(line if line else " ")
        run.font.name = "Consolas"
        run._element.rPr.rFonts.set(qn("w:eastAsia"), "Consolas")
        run.font.size = Pt(8)
    doc.add_paragraph()


def add_metadata_table(doc):
    table = doc.add_table(rows=4, cols=4)
    table.style = "Table Grid"
    rows = [
        ("项目名称", "学生成绩管理系统项目拓展", "完成时间", "2026 年 6 月"),
        ("开发语言", "C 语言 / C99", "运行方式", "控制台菜单"),
        ("核心结构", "单链表", "数据保存", "文本文件"),
        ("角色权限", "教师、学生", "默认教师账号", "teacher / 123456"),
    ]
    for row, values in zip(table.rows, rows):
        for index, value in enumerate(values):
            set_cell_text(row.cells[index], value, bold=index % 2 == 0)
            if index % 2 == 0:
                set_cell_shading(row.cells[index], "F2F4F7")


def build_doc(screenshots):
    doc = Document(str(TEMPLATE))
    clear_document(doc)
    section = doc.sections[0]
    section.top_margin = Inches(1)
    section.bottom_margin = Inches(1)
    section.left_margin = Inches(1)
    section.right_margin = Inches(1)

    styles = doc.styles
    styles["Normal"].font.name = "Calibri"
    styles["Normal"]._element.rPr.rFonts.set(qn("w:eastAsia"), "SimSun")
    styles["Normal"].font.size = Pt(11)

    title = doc.add_paragraph()
    title.alignment = WD_ALIGN_PARAGRAPH.CENTER
    run = title.add_run("《程序设计课程实践》设计文档")
    run.bold = True
    run.font.name = "Calibri"
    run._element.rPr.rFonts.set(qn("w:eastAsia"), "SimHei")
    run.font.size = Pt(20)
    run.font.color.rgb = RGBColor(11, 37, 69)

    subtitle = doc.add_paragraph()
    subtitle.alignment = WD_ALIGN_PARAGRAPH.CENTER
    run = subtitle.add_run("项目名称：学生成绩管理系统项目拓展")
    run.font.name = "Calibri"
    run._element.rPr.rFonts.set(qn("w:eastAsia"), "SimSun")
    run.font.size = Pt(12)

    add_metadata_table(doc)

    add_heading(doc, "1、题目", level=1)
    add_body(doc, "学生成绩管理系统项目拓展：使用链表代替结构体数组处理学生信息；设置教师和学生两类用户角色并赋予不同权限；完善文件保存、输入校验、成绩统计、排序查询等功能，提升系统可用性。")

    add_heading(doc, "2、小组成员分工", level=1)
    table = doc.add_table(rows=2, cols=4)
    table.style = "Table Grid"
    headers = ["学号", "姓名", "完成工作", "工作量占比"]
    for i, header in enumerate(headers):
        set_cell_text(table.rows[0].cells[i], header, bold=True)
        set_cell_shading(table.rows[0].cells[i], "F2F4F7")
    values = ["", "", "需求分析、链表设计、角色权限设计、编码实现、测试与文档整理", "100%"]
    for i, value in enumerate(values):
        set_cell_text(table.rows[1].cells[i], value)

    add_heading(doc, "3、程序设计思路", level=1)
    add_body(doc, "系统采用模块化设计，分为主控菜单、学生链表管理和用户权限管理三个部分。学生信息不再存放在固定长度结构体数组中，而是通过 Student 节点的 next 指针组成单链表，从而支持动态增删，不需要预先限制学生数量。")
    add_bullet(doc, "链表设计：每个学生节点保存学号、姓名、性别、班级、语文、数学、英语成绩；总分和平均分由函数实时计算，避免冗余数据不一致。")
    add_bullet(doc, "权限设计：教师账号可以增删改查、显示全部、排序、统计并保存数据；学生账号绑定自己的学号，只能查看本人信息和修改密码。")
    add_bullet(doc, "文件保存：students.txt 保存学生成绩，users.txt 保存账号、密码、角色和绑定学号。首次运行如果文件不存在，系统自动写入示例数据。")
    add_bullet(doc, "体验完善：菜单循环清晰，输入错误会提示重输；成绩限制在 0 到 100；添加学生时检查学号重复；删除前要求确认；排序按照总分降序显示排名。")

    add_heading(doc, "4、程序源码", level=1)
    for source_name in ["student.h", "student.c", "user.h", "user.c", "main.c"]:
        add_code_block(doc, source_name, (ROOT / source_name).read_text(encoding="utf-8"))

    add_heading(doc, "5、运行截图", level=1)
    captions = [
        "教师登录后查看全部学生并按总分排序",
        "教师端成绩统计",
        "学生登录后仅能查看本人信息",
    ]
    for caption, image_path in zip(captions, screenshots):
        add_body(doc, caption)
        paragraph = doc.add_paragraph()
        paragraph.alignment = WD_ALIGN_PARAGRAPH.CENTER
        paragraph.add_run().add_picture(str(image_path), width=Inches(6.4))

    add_heading(doc, "6、测试结果", level=1)
    add_bullet(doc, "编译命令 gcc -std=c99 -Wall -Wextra -o score_system.exe main.c student.c user.c 执行成功。")
    add_bullet(doc, "教师账号 teacher / 123456 可进入教师菜单，完成显示、排序、统计、保存等操作。")
    add_bullet(doc, "学生账号 2026001 / 123456 进入学生菜单后，只能查看本人信息和修改密码。")
    add_bullet(doc, "错误账号登录失败会提示检查用户名和密码，旧密码错误时不能修改密码。")

    doc.save(str(OUTPUT))


def main():
    teacher_output = run_program("1\nteacher\n123456\n5\n\n6\n\n0\n0\n")
    statistics_output = run_program("1\nteacher\n123456\n7\n\n0\n0\n")
    student_output = run_program("1\n2026001\n123456\n1\n\n0\n0\n")

    screenshots = [
        make_console_image(teacher_output, "01_teacher_sort.png", "Teacher: list and sort"),
        make_console_image(statistics_output, "02_teacher_statistics.png", "Teacher: statistics"),
        make_console_image(student_output, "03_student_view.png", "Student: view own score"),
    ]
    build_doc(screenshots)
    print(OUTPUT)


if __name__ == "__main__":
    main()
