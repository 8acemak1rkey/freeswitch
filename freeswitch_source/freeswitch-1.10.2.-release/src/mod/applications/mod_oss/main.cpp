// #define USE_IMPORT_EXPORT
// #include"iostream"

// #include "aws\s3\S3Client.h"
// #include "aws\core\Aws.h"
// #include "aws\core\auth\AWSCredentialsProvider.h"
// #include <iostream>
// #include <fstream>
// using namespace Aws::S3;
// using namespace Aws::S3::Model;
// using namespace std;

// #include "aws\s3\model\PutObjectRequest.h"
// #include "aws\s3\model\GetObjectRequest.h"
// #include <aws/s3/model/ListObjectsRequest.h>

// bool uploadfile(std::string BucketName, std::string objectKey, std::string pathkey)
// {
//     Aws::SDKOptions m_options;
//     S3Client* m_client = { NULL };

//     Aws::InitAPI(m_options);
//     Aws::Client::ClientConfiguration cfg;
//     cfg.endpointOverride = "192.111.111.111:901";  // S3服务器地址和端口
//     cfg.scheme = Aws::Http::Scheme::HTTP;
//     cfg.verifySSL = false;
//     Aws::Auth::AWSCredentials cred("2222", "23666");
//     m_client = new S3Client(cred, cfg,
//         Aws::Client::AWSAuthV4Signer::PayloadSigningPolicy::Always, false);
//     PutObjectRequest putObjectRequest;
//     //BucketName桶的名称，如cplus；objectKeyoss上文件的名称，如11.txt,此处要设置好文件的后缀类型，因此其是唯一的，不然不同文件不就重名了；pathkey，待上传的数据的本地路径，即文件本身
//     putObjectRequest.WithBucket(BucketName.c_str()).WithKey(objectKey.c_str());
//     auto input_data = Aws::MakeShared<Aws::FStream>("PutObjectInputStream",  pathkey.c_str(), std::ios_base::in |
//     std::ios_base::binary); putObjectRequest.SetBody(input_data); auto putObjectResult =
//     m_client->PutObject(putObjectRequest); if (putObjectResult.IsSuccess())
//     {
//         std::cout << "Done!" << std::endl;
//         return true;
//     }
//     else
//     {
//         std::cout << "PutObject error: " <<
//             putObjectResult.GetError().GetExceptionName() << " " <<
//             putObjectResult.GetError().GetMessage() << std::endl;
//         return false;
//     }

//     if (m_client != nullptr)
//     {
//         delete m_client;
//         m_client = NULL;
//     }
//     Aws::ShutdownAPI(m_options);
// }

// bool downloadfile1(std::string BucketName, std::string objectKey, std::string pathkey)
// {
//     Aws::SDKOptions m_options;
//     S3Client* m_client = { NULL };

//     Aws::InitAPI(m_options);
//     Aws::Client::ClientConfiguration cfg;
//     cfg.endpointOverride = "192.111.111.111:901";  // S3服务器地址和端口
//     cfg.scheme = Aws::Http::Scheme::HTTP;
//     cfg.verifySSL = false;

//     Aws::Auth::AWSCredentials cred("123", "2222");

//     m_client = new S3Client(cred, cfg,
//         Aws::Client::AWSAuthV4Signer::PayloadSigningPolicy::Always, false);

//     Aws::S3::Model::GetObjectRequest object_request;
//     object_request.WithBucket(BucketName.c_str()).WithKey(objectKey.c_str());
//     auto get_object_outcome = m_client->GetObject(object_request);
//     if (get_object_outcome.IsSuccess())
//     {
//         Aws::OFStream local_file;
//         local_file.open(pathkey.c_str(), std::ios::out | std::ios::binary);
//         local_file << get_object_outcome.GetResult().GetBody().rdbuf();
//         std::cout << "Done!" << std::endl;
//         return true;
//     }
//     else
//     {
//         std::cout << "GetObject error: " <<
//             get_object_outcome.GetError().GetExceptionName() << " " <<
//             get_object_outcome.GetError().GetMessage() << std::endl;
//         return false;
//     }

//     if (m_client != nullptr)
//     {
//         delete m_client;
//         m_client = NULL;
//     }
//     Aws::ShutdownAPI(m_options);

//     return true;
// }

// int main()
// {
//     downloadfile1("cplus","logo.png", "C:\\Users\\OUR\\Desktop\\新建文件夹\\1.png");
//     uploadfile("cplus","", "D:/11.txt");
// }

// #include <iostream>
// #include <minio/minio.h>

// int main() {
//     // MinIO服务器的连接信息
//     std::string minioEndpoint = "192.168.19.128:9000";
//     std::string accessKey = "hd3EWdfsZGusU5jHzQW1";
//     std::string secretKey = "Yli9EWLFaajBxTv02nCIwntFEgGMhvnPviynR3lt";
//     bool useSSL = false;

//     // 创建Minio对象
//     Minio::MinioClient minio(minioEndpoint, accessKey, secretKey, useSSL);

//     // 上传文件
//     std::string bucketName = "test1";
//     std::string objectName = "cc.sh";
//     std::string filePath = "/usr/local/src/freeswitch-1.10.2.-release/cc.sh";

//     try {
//         minio.PutObject(bucketName, objectName, filePath);
//         std::cout << "File uploaded successfully." << std::endl;
//     } catch (const std::exception& e) {
//         std::cerr << "Error occurred: " << e.what() << std::endl;
//         return 1;
//     }

//     // // 下载文件
//     // std::string downloadPath = "path_to_save_downloaded_file";
//     // try {
//     //     minio.GetObject(bucketName, objectName, downloadPath);
//     //     std::cout << "File downloaded successfully." << std::endl;
//     // } catch (const std::exception& e) {
//     //     std::cerr << "Error occurred: " << e.what() << std::endl;
//     //     return 1;
//     // }

//     return 0;
// }

#include <miniocpp/client.h>

int main(int argc, char *argv[])
{
	// Create S3 base URL.
	std::cout << "Debug message..." << std::endl;
	minio::s3::BaseUrl base_url("192.168.19.128:9000", false);

	// Create credential provider.
	// minio::creds::StaticProvider provider("minioadmin", "minioadmin");
	minio::creds::StaticProvider provider("T15Qnge7SGdeCITxFU3c", "priuFq3w0T4BwoYckU1E6JprnA9LQabD2gos7nKh");

	// Create S3 client.
	minio::s3::Client client(base_url, &provider);
	std::string bucket_name = "test1";

    // ListBucketsResponse listbucketres=client.ListBuckets();
    //-------------------------------------------------------------------
    std::cout << "before before" << std::endl;
    // minio::s3::ListBucketsArgs list_args; // ListBuckets 通常不需要参数
    minio::s3::ListBucketsResponse list_resp = client.ListBuckets(); // 传入空的 args
    std::cout << "before before......" << std::endl;

        // 检查响应是否成功
        if (!list_resp) {
            std::cerr << "Error: Unable to list buckets. " << list_resp.Error() << std::endl;
            return EXIT_FAILURE;
        }
        std::cout << "Debug message: Successfully listed buckets." << std::endl;
        // --- 访问和打印存储桶列表 ---
        // ListBucketsResponse 对象包含一个名为 'buckets' 的成员，它是一个 std::vector<Bucket>
        // Bucket 是一个结构体，通常包含 'name' 和 'creationDate' 成员
        const std::list<minio::s3::Bucket>& buckets = list_resp.buckets;
        if (buckets.empty()) {
            std::cout << "No buckets found in the MinIO instance." << std::endl;
        } else {
            std::cout << "\n--- Existing Buckets ---" << std::endl;
            for (const auto& bucket : buckets) {
                // bucket.name 就是存储桶的名称
                // bucket.creationDate 是创建日期 (可能不是直接可读的格式)
                std::cout << "Bucket Name: " << bucket.name << std::endl;
                // 如果需要查看创建日期，可以尝试打印 bucket.creationDate
                // std::cout << "Creation Date: " << bucket.creationDate << std::endl; // CreationDate 是一个 time_t 或类似类型
            }
            std::cout << "-------------------------" << std::endl;
        }
    //-------------------------------------------------------------------

	// Check 'asiatrip' bucket exist or not.
    std::cout << "Debug message2..." << std::endl;
	bool exist;
	{
        std::cout << "Debug message2-1..." << std::endl;

		minio::s3::BucketExistsArgs args;
		args.bucket = bucket_name;
        std::cout << "Debug message2-2.." << std::endl;

		minio::s3::BucketExistsResponse resp = client.BucketExists(args);
        std::cout << "Debug message2-3..." << std::endl;

		if (!resp) {
			std::cout << "unable to do bucket existence check; " << resp.Error() << std::endl;
			return EXIT_FAILURE;
		}
        std::cout << "Debug message2-4..." << std::endl;


		exist = resp.exist;
	}
    std::cout << "Debug message3..." << std::endl;
	// Make 'asiatrip' bucket if not exist.
	if (!exist) {
		minio::s3::MakeBucketArgs args;
		args.bucket = bucket_name;

		minio::s3::MakeBucketResponse resp = client.MakeBucket(args);
		if (!resp) {
			std::cout << "unable to create bucket; " << resp.Error() << std::endl;
			return EXIT_FAILURE;
		}
	}

	// Upload '/home/user/Photos/asiaphotos.zip' as object name
	// 'asiaphotos-2015.zip' to bucket 'asiatrip'.
	minio::s3::UploadObjectArgs args;
	args.bucket = bucket_name;
	args.object = "cc.sh";
	args.filename = "/usr/local/src/freeswitch-1.10.2.-release/cc.sh";

	minio::s3::UploadObjectResponse resp = client.UploadObject(args);
	if (!resp) {
		std::cout << "unable to upload object; " << resp.Error() << std::endl;
		return EXIT_FAILURE;
	}

	std::cout << "'/home/user/Photos/asiaphotos.zip' is successfully uploaded as "
			  << "object 'asiaphotos-2015.zip' to bucket 'asiatrip'." << std::endl;

	return EXIT_SUCCESS;
}