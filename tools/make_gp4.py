#!/usr/bin/env python3
import argparse,datetime
from xml.sax.saxutils import quoteattr
def tree(paths):
 root={}
 for p in paths:
  n=root
  for part in p.split("/")[:-1]: n=n.setdefault(part,{})
 return root
def emit(node,depth,out):
 for name in sorted(node):
  pad="\t"*depth
  if node[name]:
   out.append("%s<dir targ_name=%s>"%(pad,quoteattr(name)));emit(node[name],depth+1,out);out.append("%s</dir>"%pad)
  else: out.append("%s<dir targ_name=%s />"%(pad,quoteattr(name)))
def main():
 ap=argparse.ArgumentParser();ap.add_argument("--out",required=True);ap.add_argument("--content-id",required=True);ap.add_argument("files",nargs="+");a=ap.parse_args()
 fs=[f.replace("\\","/") for f in a.files]
 x=['<?xml version="1.0"?>','<psproject xmlns:xsd="http://www.w3.org/2001/XMLSchema" xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance" fmt="gp4" version="1000">','<volume><volume_type>pkg_ps4_app</volume_type><volume_id>PS4VOLUME</volume_id><volume_ts>%s</volume_ts><package content_id=%s passcode="00000000000000000000000000000000" storage_type="digital50" app_type="full" /><chunk_info chunk_count="1" scenario_count="1"><chunks><chunk id="0" layer_no="0" label="Chunk #0"/></chunks><scenarios default_id="0"><scenario id="0" type="sp" initial_chunk_count="1" label="Scenario #0">0</scenario></scenarios></chunk_info></volume>'%(datetime.datetime.now().strftime("%Y-%m-%d %H:%M:%S"),quoteattr(a.content_id)),'<files img_no="0">']
 for f in fs:x.append('<file targ_path=%s orig_path=%s />'%(quoteattr(f),quoteattr(f)))
 x.extend(['</files>','<rootdir>']);emit(tree(fs),1,x);x.extend(['</rootdir>','</psproject>']);open(a.out,"w").write("\n".join(x)+"\n")
if __name__=="__main__":main()