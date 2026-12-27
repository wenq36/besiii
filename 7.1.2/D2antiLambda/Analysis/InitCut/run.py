#If you want to exit, quickly press ctrl C twice; quickly!!! <0.1s!!!
import os
import time
import sys
import argparse

def main():

  usage = 'usage: %prog [options]'
  parser = argparse.ArgumentParser(usage)
  parser.add_argument('-t', '--Type',dest='Type',help='Type',default='sigmc')
  parser.add_argument('-y', '--year',dest='year',help='year',default='22-24')
  parser.add_argument('-i', '--index',dest='index',type=int,help='start index',default=0)
  args = parser.parse_args()

  Type = args.Type
  Year = args.year
  Start_file_index = args.index
  #Type = "sigmc"
  #Year = "1011"
  #Start_file_index = 0

  if Type=="sigmc":
    Input_Dir = "/afs/ihep.ac.cn/users/w/wenquan/scratchfs/7.1.2/D2antiLambda/sigmc"
    Input_Dir = Input_Dir + "/" + Year + "/job_ana/root"
  elif Type=="sigmc_phsp":
    Input_Dir = "/besfs10/groups/nphy/users/lizhj37/7.1.0/D0ToOmegaGp/SigMC_PHSP"
    Input_Dir = Input_Dir + "/" + Year + "/job_ana/root"
  elif Type=="D0ToOmegaG":
    Input_Dir = "/besfs10/groups/nphy/users/lizhj37/7.1.0/D0ToOmegaGp/D0ToOmegaG"
    Input_Dir = Input_Dir + "/" + Year + "/job_ana/root"
  else:
    Input_Dir = "/besfs10/groups/nphy/users/lizhj37/7.1.2/DSTagROOT"
    Input_Dir = Input_Dir + "/" + Type + "/" + Year + "/root"
  file_count = len([f for f in os.listdir(Input_Dir) if os.path.isfile(os.path.join(Input_Dir, f))])
  if Start_file_index>=file_count:
    print("!!!Error!!! \nThe max index of files is %d! \nCheck your index of the start file (%d you set)!" %(file_count-1, Start_file_index))
    sys.exit()

  print("Input Dir is "+Input_Dir)
  print("file num is %d" %file_count)

  #range(start, stop, step)
  for i in range(Start_file_index,file_count,1):
    file_name = get_FileName(i)
    print("\n============================>>>>>>> Runing file: ["+file_name+"] ------------>...Loading...zzzz..")
    os.system('root -l -b -q D2antiLambda.C\'("%s","%s","%s")\'' %(Type,Year,file_name))

    try:
      time.sleep(0.1)
    #Ctrl C
    except KeyboardInterrupt:
      print("warning: exit!!!")
      break
    

def get_FileName(i):
  file_name = "xxxx"
  if i<10:
    file_name = "%d" %i
  elif i<100:
    file_name = "%d" %i
  elif i<1000:
    file_name = "%d" %i
  elif i<10000:
    file_name = "%d" %i
  return file_name

main()
