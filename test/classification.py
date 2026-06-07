import numpy as np
import math
import argparse
import pdb
import os,shutil
from PIL import Image,ImageDraw
import json
import cv2
import json


class classification(object):
    def sofmax(self,logits):
        e_x = np.exp(logits)
        probs = e_x / np.sum(e_x, axis=-1, keepdims=True)
        return probs

    def load_gd(self,path):
        with open(path) as f:
            data1 = json.load(f)
        return data1

    def load_labels(self,path):
        with open(path) as f:
            data1 = json.load(f)
        return np.asarray(data1)

    def Plot_labels_cv2(self,img, labels,probs, save_path, color_fp=(0,255,0)):

        img = np.copy(img)
        for i in range(5):
            class_name = labels[i]
            confidence = int(probs[i]*10000) #置信度
            string = class_name + str(' ')+str(confidence*0.0001)
            # print(string)
            img = cv2.putText(img, string, (5, 30+i*30), cv2.FONT_HERSHEY_SIMPLEX, 0.8, color_fp, 2)
            # img = cv2.putText(img, str('0.')+str(confidence), (250, 30+i*30), cv2.FONT_HERSHEY_SIMPLEX, 0.8, color_fp, 2)
        cv2.imwrite(save_path, img)
        return 
    #classification().detect(class_file_path,input_img_folder,fp_draw_output_path,fp_output_folder_path,fp_detection_path,ground_truth_path)对应
    def detect(self,label,image_dir,save_path,input_dir,output_dir,ground_truth):
        if os.path.exists(output_dir):
            shutil.rmtree(output_dir)
        os.mkdir(output_dir)
        txt_folder = output_dir + '/result'
        os.mkdir(txt_folder)
        
        if os.path.exists(save_path):
            shutil.rmtree(save_path)
        os.mkdir(save_path)

        label = self.load_labels(label)

        image_list = []
        out = {}
        out['top-1 accuracy'] = 0
        out['classification result'] = {}    
        for file in os.listdir(input_dir):
            img_name = str(file).split('img_')[1].replace('.npy', '')
            if img_name not in image_list:
                image_list.append(img_name)

        for img in image_list:
            for file in os.listdir(input_dir):
                if img in file:
                    ai = np.load(os.path.join(input_dir, file))
                    ai = ai.transpose(0,2,3,1).reshape(-1).astype(np.float32)
                    soft = self.sofmax(ai)
                    pred = np.argsort(soft)[::-1][:5]
                    prob = soft[pred]
                    clas = label[pred]
                    out['classification result'][img]=np.array(pred[0]).tolist()
                    f = open(os.path.join(txt_folder, img + '.txt'), mode='w')
                    for i in range(5):
                        class_name = clas[i]
                        confidence = prob[i]
                        f.write((class_name + ' ' + str(confidence) + '\n'))
                    f.close()
                    for file1 in os.listdir(image_dir):
                        if img in file1:
                            img1 = cv2.imread(os.path.join(image_dir, file1))
                            save_path1 = os.path.join(save_path, img + '.jpg')
                            self.Plot_labels_cv2(img1, clas,prob, save_path1, color_fp=(0,255,0))

        gd = self.load_gd(ground_truth)
        img_num = len(out['classification result'])
        correct = 0
        for key in out['classification result'].keys():
            if gd[key] == out['classification result'][key] :
                correct = correct + 1
        acc = correct/img_num
        out['top-1 accuracy'] = acc
        json_str = json.dumps(out,sort_keys=False,indent=4)
        with open(os.path.join(output_dir,'output.json'), 'w') as json_file:
            json_file.write(json_str)
            

