import os
import time
import shutil
import subprocess

def main():
  sample = {
    #[type,year,start index,num of job]
     1: ['D0D0','10-11',0,250],
     2: ['D+D-','10-11',0,250],
     3: ['qq','10-11',0,250],
     4: ['RR2S','10-11',0,150],
     5: ['RR1S','10-11',0,100],
     6: ['nonDD','10-11',0,100],
     7: ['ditau','10-11',0,100],
     8: ['D0D0','22',0,500],
     9: ['D+D-','22',0,500],
     10:['qq','22',0,500],
     11:['RR2S','22',0,300],
     12:['RR1S','22',0,200],
     13:['nonDD','22',0,200],
     14:['ditau','22',0,200],
     15: ['D0D0','23',0,500],
     16: ['D+D-','23',0,500],
     17:['qq','23',0,500],
     18:['RR2S','23',0,300],
     19:['RR1S','23',0,200],
     20:['nonDD','23',0,200],
     21:['ditau','23',0,200],
     22: ['D0D0','24',0,500],
     23: ['D+D-','24',0,500],
     24:['qq','24',0,500],
     25:['RR2S','24',0,300],
     26:['RR1S','24',0,200],
     27:['nonDD','24',0,200],
     28:['ditau','24',0,200],
     29:['data','10',0,100],
     30:['data','11',0,100],
     31:['data','22',0,400],
     32:['data','23',0,400],
     33:['data','24',0,400],
#    34:['semidata','10',0,50],
#    35:['semidata','11',0,50],
#    36:['semidata','22',0,200],
#    37:['semidata','23',0,200],
#    38:['semidata','24',0,200],
 #   39:['sigmc','10-11',0,100],
 #   40:['sigmc','22-24',0,100],
  }

  for key, value in sample.items():
    print(value)

  for key, value in sample.items():
    os.system("python run.py -t %s -y %s -i %d -n %d" %(value[0],value[1],value[2],value[3]))
    subprocess.call(['bash', '-c', 'cd joblist_%s_%s && pwd && source submit.sh && cd ../' %(value[0],value[1]) ])

    try:
      time.sleep(0.1)
    #Ctrl C
    except KeyboardInterrupt:
      print("warning: exit!!!")
      break

main()
