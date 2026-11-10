import sys,io
sys.stdout=io.TextIOWrapper(sys.stdout.buffer,encoding='utf8')
from docx import Document
d=Document(sys.argv[1])
for s in d.sections:
    print('SEC',s.page_width,s.page_height,s.left_margin,s.right_margin,s.top_margin,s.bottom_margin,s.start_type,s.different_first_page_header_footer)
from docx.oxml.ns import qn
body=d.element.body
for el in body.iterchildren():
    t=el.tag.split('}')[1]
    if t=='p':
        ppr=el.find(qn('w:pPr'))
        pp=''
        if ppr is not None:
            pp=' '.join(c.tag.split('}')[1]+str(dict((k.split('}')[1],v) for k,v in c.attrib.items())) for c in ppr if c.tag.split('}')[1]!='rPr')
        runs=[]
        for r in el.findall(qn('w:r')):
            rp=r.find(qn('w:rPr'))
            rs=''
            if rp is not None:
                rs=','.join(c.tag.split('}')[1]+(':'+str(list(c.attrib.values())) if c.attrib else '') for c in rp)
            txt=''.join((x.text or '') if x.tag.endswith('}t') else ('<br>' if x.tag.endswith('}br') and 'page' not in str(x.attrib.values()) else ('<PB>' if x.tag.endswith('}br') else '')) for x in r)
            runs.append(f'[{rs}]{txt!r}')
        print('P',pp,'|',' '.join(runs)[:400])
    elif t=='tbl':
        print('TBL', el.xpath('./w:tblPr')[0].xml if False else '')
        import re
        print(re.sub(r'xmlns:\w+="[^"]+"','',el.xml)[:2500])
    else: print(t, el.xml[:500] if t=='sectPr' else '')
