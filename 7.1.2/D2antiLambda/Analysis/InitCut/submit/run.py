#If you want to exit, quickly press ctrl C twice; quickly!!! <0.1s!!!
import os
import time
import shutil
import sys
import argparse

def main():

  usage = 'usage: %prog [options]'
  parser = argparse.ArgumentParser(usage)
  parser.add_argument('-t', '--Type',dest='Type',help='Type',default='sigmc')
  parser.add_argument('-y', '--year',dest='year',help='year',default='10-11')
  parser.add_argument('-i', '--index',dest='index',type=int,help='start index',default=0)
  parser.add_argument('-n', '--num',dest='num',type=int,help='num of job',default=200)
  args = parser.parse_args()

  Type = args.Type
  Year = args.year
  Start_file_index = args.index
  job_num_want = args.num
  #Type = "RR1S"
  #Year = "10-11"
  #Start_file_index = -1
  #job_num_want = 200

  if Type=="sigmc":
    Input_Dir = "/afs/ihep.ac.cn/users/w/wenquan/scratchfs/7.1.2/D2antiLambda/sigmc"
    Input_Dir = Input_Dir + "/" + Year + "/job_ana/root"
  else:
    Input_Dir = "/besfs10/groups/nphy/users/lizhj37/7.1.2/DSTagROOT"
    Input_Dir = Input_Dir + "/" + Type + "/" + Year + "/root"
  file_count = len([f for f in os.listdir(Input_Dir) if os.path.isfile(os.path.join(Input_Dir, f))])
  if Start_file_index>=file_count or Start_file_index<0:
    print("!!!Error!!! \nThe max index of files is %d! \nCheck your index of the start file (%d you set)!" %(file_count-1, Start_file_index))
    sys.exit()

  print("Input Dir is "+Input_Dir)
  print("file num is %d" %file_count)

  #joblist dir
  job_dir = "joblist_"+Type+"_"+Year
  if os.path.exists(job_dir):
    shutil.rmtree(job_dir)
  os.makedirs(job_dir)
  root_num_in_a_job = round(1.0*(file_count-Start_file_index)/job_num_want)
  if root_num_in_a_job<=0:
    root_num_in_a_job = 1

  for i in range(Start_file_index,file_count,1):
    file_name = get_FileName(i)
    #print("\n============================>>>>>>> Runing file: ["+file_name+"] ------------>...Loading...zzzz..")
    #os.system('root -l -b -q D0ToOmegaGp.C\'("%s","%s","%s")\'' %(Type,Year,file_name))

    job_index = int(1.0*(i - Start_file_index)/root_num_in_a_job)
    job = '%s/job_%d.sh' %(job_dir,job_index)
    if not os.path.exists(job):
      with open (job,'w') as f:
        f.write('cd /afs/ihep.ac.cn/users/w/wenquan/scratchfs/7.1.2/D2antiLambda/Analysis/InitCut\n')
        f.write('root -l -b -q D2antiLambda.C\'("%s","%s","%s")\'' %(Type,Year,file_name))
    else:
      with open(job, "a") as f:
        f.write('\nroot -l -b -q D2antiLambda.C\'("%s","%s","%s")\'' %(Type,Year,file_name))
    if (i - Start_file_index+1)>=((job_index+1)*root_num_in_a_job) or i==(file_count-1):
      print("\n-----------++++++++--------->>>>>>> Add to job: [%s] oOoOoOoOoOoOoOoOoOoOoOoOoOoOoOoOoOoOoOoO" % job)
      os.system('chmod 755 %s' %(job))

    try:
      time.sleep(0.1)
    #Ctrl C
    except KeyboardInterrupt:
      print("warning: exit!!!")
      break

  number = str(job_index+1)
  os.system("cat submit_temp.sh | sed 's?NUMBER?"+number+"?g' > %s/submit.sh" % job_dir)
    

def get_FileName(i):
  file_name = "xxxx"
  if i<10:
    file_name = "000%d" %i
  elif i<100:
    file_name = "00%d" %i
  elif i<1000:
    file_name = "0%d" %i
  elif i<10000:
    file_name = "%d" %i
  return file_name

main()
