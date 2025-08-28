//
// Created by yfzx on 2023/3/22.
//
//
// Created by yfzx on 2023/3/14.
//


#include "minio_test.h"

/// 鍒ゆ柇寰呬笂浼犵殑鏂囦欢鏄惁瀛樺湪
inline bool file_exists(const string& name)
{
    struct stat buffer;
    return (stat(name.c_str(), &buffer) == 0);
}

/// 鍒濆鍖朣3杩炴帴
S3Client InitS3Client(const Aws::String IPPort, const Aws::String& accessKeyId, const Aws::String& secretKey, std::string securityToken){
    // 鍒濆鍖?S3 Client
    Aws::Client::ClientConfiguration cfg;
    cfg.endpointOverride = IPPort;
    cfg.scheme = Aws::Http::Scheme::HTTP;
    cfg.verifySSL = false;

    Aws::Auth::AWSCredentials cred(accessKeyId, secretKey, securityToken);
    S3Client client(cred, cfg,
                    Aws::Client::AWSAuthV4Signer::PayloadSigningPolicy::Always, false);
    return client;
}


/// 浠嶮INIO涓笅杞芥枃浠舵垨鏁版嵁
bool doGetObject(const Aws::String &objectKey, const Aws::String &fromBucket, S3Client client, const Aws::String savePath,const Aws::String &region)
{
    /// 鍒濆鍖栦笅杞借姹?
    Aws::S3::Model::GetObjectRequest object_request;
    object_request.SetBucket(fromBucket);
    object_request.SetKey(objectKey);

    /// 浠嶴3鏈嶅姟鍣ㄤ腑涓嬭浇鏁版嵁
    Aws::S3::Model::GetObjectOutcome get_object_outcome = client.GetObject(object_request);

    if (get_object_outcome.IsSuccess()) {
        /// 淇濆瓨鏂囦欢
        Aws::OFStream local_file;
        local_file.open(savePath, std::ios::out | std::ios::binary);
        local_file << get_object_outcome.GetResultWithOwnership().GetBody().rdbuf();
        std::cout << "Done!" << std::endl;
        return true;
    } else {
        auto err = get_object_outcome.GetError();
        std::cout << "Error: GetObject: " << err.GetExceptionName() << ": " << err.GetMessage() << std::endl;
        return false;
    }
}

/// 寰€MINIO涓婁笂浼犳枃浠舵垨鏁版嵁
bool doPutObject(const Aws::String &objectKey, const Aws::String &fromBucket, S3Client client, const string& file_name, const Aws::String &region)
{
    // 鍒ゆ柇鏂囦欢鏄惁瀛樺湪
    if (!file_exists(file_name)) {
        cout << "ERROR: 鎵句笉鍒拌繖涓枃浠讹紝杩欎釜鏂囦欢涓嶅瓨鍦?"
             << endl;
        return false;
    }

    // 鍒濆鍖栦笂浼犺姹?
    Aws::S3::Model::PutObjectRequest object_request;
    object_request.SetBucket(fromBucket);
    object_request.SetKey(objectKey);

    // 寤虹珛鏂囦欢杈撳叆涓叉祦锛屽彲涓轰换浣曚覆娴?
    const shared_ptr<Aws::IOStream> input_data =
            Aws::MakeShared<Aws::FStream>("SampleAllocationTag",
                                          file_name.c_str(),
                                          ios_base::in | ios_base::binary);
    object_request.SetBody(input_data);

    /// 寮€濮嬩笂浼犺嚦S3
    Aws::S3::Model::PutObjectOutcome put_object_outcome = client.PutObject(object_request);

    if (!put_object_outcome.IsSuccess()) {
        auto error = put_object_outcome.GetError();
        cout << "ERROR: " << error.GetExceptionName() << ": "
             << error.GetMessage() << endl;
        return false;
    }else {
        cout << "success" << endl;
        return true;
    }
}

// 鍚姩涓婁紶绋嬪簭
bool StartUpLoad(std::string Ips, std::string acccessKey, std::string secretKeyS, std::string bucket_names, std::string object_names, std::string imagename, std::string securityToken){
    // 鍒濆鍖?
    Aws::SDKOptions options;
    options.loggingOptions.logLevel = Aws::Utils::Logging::LogLevel::Debug;
    Aws::InitAPI(options);

    // 璁剧疆ip銆乤cccessKey銆乻ecretKey
    Aws::String IP = Ips;
    Aws::String accessKeyId = acccessKey;
    Aws::String secretKey = secretKeyS;

    S3Client client;
    client = InitS3Client(IP, accessKeyId, secretKey, securityToken);

    Aws::InitAPI(options);
    {
        // 璁剧疆涓婁紶鐨勭洰鏍囨《鍜屾枃浠惰矾寰?
        const Aws::String bucket_name = bucket_names;
        const Aws::String object_name = object_names;
        if (!doPutObject(object_name, bucket_name, client, imagename, " ")) {
            std::string errorInfo =  object_name + " 涓婁紶澶辫触";
            writeLog(L_ERROR, errorInfo.c_str());
            return false;
        }
    }
    writeLog(L_INFO, "====> 鏂囦欢涓婁紶鎴愬姛");
    return true;
}


// 鍚姩涓嬭浇绋嬪簭
bool StartDownLoad(std::string Ips, std::string acccessKey, std::string secretKeyS, std::string bucket_name, std::string downPath, std::string imagePath, std::string securityToken,
    bool &flags){
    // 鍒濆鍖朅ws API
    Aws::SDKOptions options;
    options.loggingOptions.logLevel = Aws::Utils::Logging::LogLevel::Debug;
    Aws::InitAPI(options);

    /// 璁剧疆ip銆乤cccessKey銆乻ecretKey
    Aws::String IP = Ips;
    Aws::String accessKeyId = acccessKey;
    Aws::String secretKey = secretKeyS;

    /// 鍒濆鍖朣3鏈嶅姟
    S3Client client = InitS3Client(IP, accessKeyId, secretKey, securityToken);

    /// 鏍规嵁get鎺ュ彛鐨勬《鍚嶇О璁剧疆鏂囦欢鎵€鍦ㄧ殑妗?
    Aws::S3::Model::Bucket temps{};
    std::string stringK = bucket_name;
    temps.SetName(stringK);

    /// 鏌ユ壘MINIO鐩稿叧鏁版嵁
    Aws::S3::Model::ListObjectsRequest objects_request;
    objects_request.WithBucket(temps.GetName());   /// 璁剧疆妗惰矾寰?
    objects_request.SetPrefix(downPath);   /// 璁剧疆鏂囦欢澶硅矾寰?

    auto list_objects_outcome = client.ListObjects(objects_request);  /// 鍒ゆ柇瀛樺偍妗跺強鐩稿叧杩炴帴鏄惁鏈夋晥

    if (flags){
        writeLog(L_INFO, "====> 鏂囦欢涓嬭浇缁堟");
        return false;
    }
    if (list_objects_outcome.IsSuccess())
    {
        /// 鑾峰彇璇ョ洰褰曚笅鐨勫墠涓€鍗冧釜鏂囦欢
        Aws::Vector<Aws::S3::Model::Object> object_list =
                list_objects_outcome.GetResult().GetContents();

        if (object_list.size() == 1000){

            /// 褰撲笅杞芥暟閲忓ぇ浜庝竴鍗冩椂 寰幆涓嬭浇鏂囦欢
            while(object_list.size() == 1000){
                auto finally_object = object_list[0];
                for (auto const &s3_object : object_list)
                {
                    if (flags){
                        writeLog(L_INFO, "====> 鏂囦欢涓嬭浇缁堟");
                        return false;
                    }
                    /// 璁剧疆妗跺悕绉?
                    const Aws::String bucket_name = stringK;
                    /// 璁剧疆寰呬笅杞界殑鏂囦欢鍚嶇О
                    const Aws::String object_name = s3_object.GetKey();
                    /// 璁剧疆淇濆瓨鏂囦欢璺緞鍙婃枃浠跺悕绉?
                    std::string NewPath;
                    size_t indexNew = object_name.find_last_of('/');
                    NewPath = object_name.substr(indexNew + 1, object_name.length());
                    const Aws::String SavePath = imagePath + NewPath;
                    size_t indexK = downPath.find_last_of('/');
                    std::string newPathEs = downPath.substr(0, indexK);
                    std::string strK;
                    strK = imagePath + "/" + NewPath;
                    const Aws::String SavePaths = strK;

                    //绛涢€夋暟鎹?
                    std::string fileName;
                    size_t index = object_name.find_last_of('.');
                    fileName = object_name.substr(index + 1, object_name.length());
                    if (fileName == "JPG" || fileName == "jpeg" || fileName == "JPEG" || fileName == "jpg"){
                        /// 鍚姩涓嬭浇
                        if (!doGetObject(object_name, bucket_name, client,SavePaths,"")) {
                            std::string errorInfo =  object_name + " 涓嬭浇澶辫触";
                            writeLog(L_ERROR, errorInfo.c_str());
                            continue;
                        }
                    }
                }
                finally_object = object_list[999];
                /// 閲嶆柊閰嶇疆鐩稿叧璺緞
                objects_request.WithBucket(temps.GetName());   /// 璁剧疆妗惰矾寰?
                objects_request.SetPrefix(finally_object.GetKey());   /// 璁剧疆鏂版枃浠跺す璺緞

                list_objects_outcome = client.ListObjects(objects_request);  /// 鍒ゆ柇瀛樺偍妗跺強鐩稿叧杩炴帴鏄惁鏈夋晥
                if (list_objects_outcome.IsSuccess()){
                    object_list = list_objects_outcome.GetResult().GetContents();
                }else{
                    writeLog(L_ERROR, "====> 鍐嶆杩炴帴澶辫触");
                }
            }
            for (auto const &s3_object : object_list)
            {
                if (flags){
                    writeLog(L_INFO, "====> 鏂囦欢涓嬭浇缁堟");
                    return false;
                }
                /// 璁剧疆妗跺悕绉?
                const Aws::String bucket_name = stringK;
                /// 璁剧疆寰呬笅杞界殑鏂囦欢鍚嶇О
                const Aws::String object_name = s3_object.GetKey();
                /// 璁剧疆淇濆瓨鏂囦欢璺緞鍙婃枃浠跺悕绉?
                std::string NewPath;
                size_t indexNew = object_name.find_last_of('/');
                NewPath = object_name.substr(indexNew + 1, object_name.length());
                const Aws::String SavePath = imagePath + NewPath;
                size_t indexK = downPath.find_last_of('/');
                std::string newPathEs = downPath.substr(0, indexK);

                std::string strK;
                strK = imagePath + "/" + NewPath;
                const Aws::String SavePaths = strK;

                //绛涢€夋暟鎹?
                std::string fileName;
                size_t index = object_name.find_last_of('.');
                fileName = object_name.substr(index + 1, object_name.length());
                if (fileName == "JPG" || fileName == "jpeg" || fileName == "JPEG" || fileName == "jpg"){
                    /// 鍚姩涓嬭浇
                    if (!doGetObject(object_name, bucket_name, client,SavePaths,"")) {
                        std::string errorInfo =  object_name + " 涓嬭浇澶辫触";
                        writeLog(L_ERROR, errorInfo.c_str());
                        continue;
                    }
                }
            }
        }else{
            for (auto const &s3_object : object_list)
            {
                if (flags){
                    writeLog(L_INFO, "====> 鏂囦欢涓嬭浇缁堟");
                    return false;
                }
                /// 璁剧疆妗跺悕绉?
                const Aws::String bucket_name = stringK;
                /// 璁剧疆寰呬笅杞界殑鏂囦欢鍚嶇О
                const Aws::String object_name = s3_object.GetKey();
                /// 璁剧疆淇濆瓨鏂囦欢璺緞鍙婃枃浠跺悕绉?
                std::string NewPath;
                size_t indexNew = object_name.find_last_of('/');
                NewPath = object_name.substr(indexNew + 1, object_name.length());
                const Aws::String SavePath = imagePath +  NewPath;
                size_t indexK = downPath.find_last_of('/');
                std::string newPathEs = downPath.substr(0, indexK);
//                indexK = newPathEs.find_last_of('/');
//                std::string strK = newPathEs.substr(indexK, newPathEs.length()) + '/';
//                strK = imagePath + strK + NewPath;
                std::string strK;
                strK = imagePath + "/" + NewPath;
                const Aws::String SavePaths = strK;

                //绛涢€夋暟鎹?
                std::string fileName;
                size_t index = object_name.find_last_of('.');
                fileName = object_name.substr(index + 1, object_name.length());
                if (fileName == "JPG" || fileName == "jpeg" || fileName == "JPEG" || fileName == "jpg"){
                    /// 鍚姩涓嬭浇
                    if (!doGetObject(object_name, bucket_name, client,SavePaths,"")) {
                        std::string errorInfo =  object_name + " 涓嬭浇澶辫触";
                        writeLog(L_ERROR, errorInfo.c_str());
                        continue;
                    }
                }

            }
        }

    }
    writeLog(L_INFO, "====> 鏂囦欢涓嬭浇鎴愬姛");
    return true;
}

// MINIO 鍒囩墖涓婁紶
bool mainCutUpload(std::string Ips, std::string acccessKey, std::string secretKeyS, std::string bucket_names, std::string object_names, std::string imagename, std::string securityToken){


    Aws::SDKOptions options;
    options.loggingOptions.logLevel = Aws::Utils::Logging::LogLevel::Debug;
    Aws::InitAPI(options);

    Aws::String IP = Ips;
    Aws::String accessKeyId = acccessKey;
    Aws::String secretKey = secretKeyS;

    /// 鍒濆鍖朣3鏈嶅姟
    S3Client client = InitS3Client(IP, accessKeyId, secretKey, securityToken);

    Aws::InitAPI(options);
    {
        /// 璁剧疆涓婁紶鐨勭洰鏍囨《鍜屾枃浠惰矾寰?
        const Aws::String bucket_name = bucket_names;
        const Aws::String object_name = object_names;
        std::string bucket = bucket_name;
        std::string key = object_name;

        /// 鍒濆鍖栧垎鍧椾笂浼犱换鍔?
        Aws::S3::Model::CreateMultipartUploadRequest create_request;
        create_request.SetBucket(bucket.c_str());
        create_request.SetKey(key.c_str());
        Aws::S3::Model::CreateMultipartUploadOutcome outcome = client.CreateMultipartUpload(create_request);

        /// 鑾峰彇涓婁紶ID
        std::string upload_id = outcome.GetResult().GetUploadId();
        std::cout << "upload id is:" << upload_id << std::endl;

        /// 鍒涘缓鍒嗘涓婁紶杈撳嚭
        if (!outcome.IsSuccess()) {
            auto err = outcome.GetError();
            std::cout << "Error: CreateMultipartUpload: " <<
                      err.GetExceptionName() << ": " << err.GetMessage() << std::endl;
            return false;
        }
        else
            std::cout << "Success: CreateMultipartUpload: " << bucket << std::endl;

        std::cout << "Success: CreateMultipartUpload: " << outcome.GetResult().GetBucket() << std::endl;
        std::cout << "Success: CreateMultipartUpload: " << outcome.GetResult().GetKey() << std::endl;
        std::cout << "Success: CreateMultipartUpload: " << outcome.GetResult().GetUploadId() << std::endl;

        Aws::String UploadId = upload_id;

        /// 鍚姩鍒嗗潡涓婁紶
        Aws::S3::Model::UploadPartRequest request1;
        request1.SetBucket(bucket);
        request1.SetKey(key);

        /// 姣忎釜鍒嗙墖澶у皬
        long partSize = 5 * 1024 * 1024;

        /// 璇诲彇鏂囦欢
        std::fstream file(imagename.c_str(),std::ios::in | std::ios::binary);
        file.seekg(0,std::ios::end);
        long fileSize = file.tellg();   /// 鑾峰彇鏂囦欢澶у皬
        file.seekg(0, std::ios::beg);
        char* buffer = new char[partSize];  // 瀹氫箟缂撳瓨

        /// 鍒濆鍖栦笂浼犲彉閲?
        long filePosition = 0;
        Aws::Vector<Aws::S3::Model::CompletedPart> completeParts;
        int partNumber = 1;

        /// 寮€濮嬩笂浼?
        while(filePosition < fileSize){
            partSize = std::min(partSize,(fileSize - filePosition));
            file.read(buffer,partSize);
            Aws::S3::Model::UploadPartRequest uploadPartRequest;
            uploadPartRequest.WithBucket(bucket).WithKey(key).WithUploadId(UploadId).WithPartNumber(partNumber).WithContentLength(partSize);
            Aws::String str(buffer,partSize);
            auto input_data = Aws::MakeShared<Aws::StringStream>("UploadPartStream",str);
            uploadPartRequest.SetBody(input_data);
            filePosition += partSize;
            auto uploadPartResult = client.UploadPart(uploadPartRequest);
            completeParts.push_back(Aws::S3::Model::CompletedPart().WithETag(uploadPartResult.GetResult().GetETag()).WithPartNumber(partNumber));
            memset(buffer, 0, partSize);
            ++partNumber;
        }

        // 瀹屾垚鍒嗗潡涓婁紶
        Aws::S3::Model::CompleteMultipartUploadRequest request2;
        request2.SetBucket(bucket);
        request2.SetKey(key);
        request2.SetUploadId(UploadId);
        Aws::S3::Model::CompletedMultipartUpload completed_multipart_upload;

        completed_multipart_upload.SetParts(completeParts);
        request2.SetMultipartUpload(completed_multipart_upload);
        Aws::S3::Model::CompleteMultipartUploadOutcome outcome3 = client.CompleteMultipartUpload(request2);

        if (outcome3.IsSuccess()) {
            std::cout << "Success: CompleteMultipartUpload " << std::endl;
            return true;
        }
        else
        {
            std::cout << "Error: CompleteMultipartUpload: " <<
                      outcome.GetError().GetMessage() << std::endl;
            return false;
        }

    }
}