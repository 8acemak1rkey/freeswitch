//
// Created by yfzx on 2023/3/22.
//

#ifndef ELECTRIFIED_WIRE_NETTING_MINIOGETANDPUT_H
#define ELECTRIFIED_WIRE_NETTING_MINIOGETANDPUT_H


#include <iostream>
#include <../logs/logs.h>
#include <aws/core/http/HttpRequest.h>
#include <aws/s3/S3Client.h>
#include <aws/s3/model/CreateBucketRequest.h>
#include <aws/core/Aws.h>
#include <aws/core/auth/AWSCredentialsProvider.h>
#include <aws/s3/model/ListObjectsRequest.h>
#include <aws/s3/model/Object.h>
#include <aws/s3/model/GetObjectRequest.h>
#include <aws/s3/model/PutObjectRequest.h>
#include <aws/s3/model/CreateMultipartUploadRequest.h>
#include <aws/core/utils/HashingUtils.h>
#include <aws/s3/model/CompleteMultipartUploadRequest.h>
#include <aws/s3/model/UploadPartRequest.h>
#include <fstream>
#include <sys/stat.h>

using namespace Aws::S3;
using namespace Aws::S3::Model;
using namespace std;


S3Client InitS3Client(const Aws::String IPPort, const Aws::String& accessKeyId, const Aws::String& secretKey, std::string securityToken);


inline bool file_exists(const string& name);


bool doGetObject(const Aws::String &objectKey, const Aws::String &fromBucket, S3Client client, const Aws::String savePath,const Aws::String &region);


bool doPutObject(const Aws::String &objectKey, const Aws::String &fromBucket, S3Client client, const string& file_name, const Aws::String &region);


bool StartUpLoad(std::string Ips, std::string acccessKey, std::string secretKeyS, std::string bucket_name, std::string object_name, std::string imagename, std::string securityToken);


bool StartDownLoad(std::string Ips, std::string acccessKey, std::string secretKeyS, std::string bucket_name, std::string downPath, std::string imagePath, std::string securityToken, bool &flag);


bool mainCutUpload(std::string Ips, std::string acccessKey, std::string secretKeyS, std::string bucket_names, std::string object_names, std::string imagename, std::string securityToken);
#endif //ELECTRIFIED_WIRE_NETTING_MINIOGETANDPUT_H