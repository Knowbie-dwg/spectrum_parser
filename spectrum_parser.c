#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// 定义最大数据点数量
#define MAX_DATA_POINTS 4000
// 定义缓冲区大小
#define BUFFER_SIZE 1024 * 1024  // 1MB缓冲区

// 查找spectrumData数组的起始位置
char* find_spectrum_data_start(char* buffer) {
    char* start = strstr(buffer, "\"spectrumData\":[");
    if (start == NULL) {
        return NULL;
    }
    // 移动到数组实际数据开始的位置
    return start + strlen("\"spectrumData\":[");
}

// 从缓冲区提取spectrumData数据
int extract_spectrum_data(char* buffer, double* data, int max_points) {
    char* start = find_spectrum_data_start(buffer);
    if (start == NULL) {
        printf("未找到spectrumData字段\n");
        return -1;
    }
    
    char* end = strstr(start, "]");
    if (end == NULL) {
        printf("未找到spectrumData数组的结束标志\n");
        return -1;
    }
    // 临时终止字符串，方便处理
    *end = '\0';
    
    int count = 0;
    char* token = strtok(start, ",");
    
    while (token != NULL && count < max_points) {
        // 跳过空白字符
        while (isspace((unsigned char)*token)) token++;
        
        // 转换为数值
        data[count] = atof(token);
        count++;
        
        token = strtok(NULL, ",");
    }
    
    // 恢复原字符
    *end = ']';
    
    return count;
}

// 计算相对光谱值
void calculate_relative_spectrum(double* original, double* relative, int count) {
    if (count <= 0) return;
    
    // 找到最大值
    double max_val = original[0];
    for (int i = 1; i < count; i++) {
        if (original[i] > max_val) {
            max_val = original[i];
        }
    }
    
    // 计算相对值 (百分比)
    for (int i = 0; i < count; i++) {
        relative[i] = (original[i] / max_val);
    }
}

// 保存结果到文件
void save_results(double* original, double* relative, int count, const char* filename) {
    FILE* fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("无法打开文件 %s 进行写入\n", filename);
        return;
    }
    
    // 写入表头
    //fprintf(fp, "索引\t波长(nm)\t原始光谱值(W/(m²·nm))\t相对光谱值(%%)\n");
    
        double er = 0;
        double eg = 0 ;
        double eb =0; 
    // 写入数据
    for (int i = 0; i < count; i++) {
        double wavelength = 380.0 + i * 0.1;  // 索引0对应380.0nm，间隔0.1nm
       
	if(i%10==0)
	{		
	//printf( "%d %f %f %.4f\n", i, wavelength, original[i], relative[i]);
	if(wavelength>434.0 && wavelength<466.0)
	{
		eb+=relative[i]; 
		printf( "eb : %f %f %.4f\n",  wavelength, original[i], relative[i]);
	//fprintf(fp, "%d\t%.1f\t%e\t%.4f\n", i, wavelength, original[i], relative[i]);
	}
	
	if(wavelength>514.0 && wavelength<546.0)
	
	{
		eg+=relative[i]; 
		printf( "eg : %f %f %.4f\n",  wavelength, original[i], relative[i]);
	//fprintf(fp, "%d\t%.1f\t%e\t%.4f\n", i, wavelength, original[i], relative[i]);
	}
	if(wavelength>629.0 && wavelength<661.0)
	{
		er+=relative[i]; 
	//fprintf(fp, "%d\t%.1f\t%e\t%.4f\n", i, wavelength, original[i], relative[i]);
		printf( "er: %f %f %.4f\n", wavelength, original[i], relative[i]);
	}
	}
	//fprintf(fp, "%d\t%.1f\t%e\t%.4f\n", i, wavelength, original[i], relative[i]);
    }
    
    //fprintf(fp, "eb:%f\teg:%f\ter:%f\ter/eg:%f\teb/eg:%f\n", eb, eg, er,(er/eg),(eb/eg));
    fprintf(fp, "er/eg:%f\teb/eg:%f\n", (er/eg),(eb/eg));
    printf("er/eg eb/eg  = %f %f %f %f %f\r\n",eb,eg,er,(er/eg),(eb/eg));
    //printf("eb eg er er/eg eb/eg  = %f %f %f %f %f\r\n",eb,eg,er,(er/eg),(eb/eg));
    fclose(fp);
    printf("结果已保存到 %s\n", filename);
}

int main(int argc, char* argv[]) {
    // 检查命令行参数
    
    // 打开文件
    FILE* fp = fopen("./raw", "r");
    if (fp == NULL) {
        printf("无法打开文件 %s\n", argv[1]);
        return 1;
    }
    
    // 分配缓冲区
    char* buffer = (char*)malloc(BUFFER_SIZE);
    if (buffer == NULL) {
        printf("内存分配失败\n");
        fclose(fp);
        return 1;
    }
    
    // 读取文件内容
    size_t bytes_read = fread(buffer, 1, BUFFER_SIZE - 1, fp);
    buffer[bytes_read] = '\0';  // 添加字符串终止符
    fclose(fp);
    
    // 提取光谱数据
    double original_data[MAX_DATA_POINTS];
    int data_count = extract_spectrum_data(buffer, original_data, MAX_DATA_POINTS);
    
    if (data_count <= 0) {
        printf("提取光谱数据失败\n");
        free(buffer);
        return 1;
    }
    
    printf("成功提取 %d 个光谱数据点\n", data_count);
    
    // 计算相对光谱值
    double relative_data[MAX_DATA_POINTS];
    calculate_relative_spectrum(original_data, relative_data, data_count);
    
    // 保存结果
    save_results(original_data, relative_data, data_count, "spectrum_results.txt");
    
    // 释放资源
    free(buffer);
    
    return 0;
}
