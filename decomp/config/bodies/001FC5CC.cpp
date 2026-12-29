s32 nn::jpeg::ExifJpegEncoder::encodePicture(void* output, u32 outputSize, void* picture, u32 width, u32 height, u32 quality, JpegSampling sampling, JpegPixelFormat format, bool hasThumbnail, nn::jpeg::EncodeParam* param)
{
    s32 errorCode;
    s32 v;
    u32 stride = param->mStride;
    if (((s32)picture & 3) == 0) {
        if (param->mDsiData) {
            if (outputSize < 0x32000) {
                if ((s32)width != 0x280) {
                    if ((s32)width != 0xA0 || (s32)height != 0x78) goto L24;
                } else if ((s32)height != 0x1E0) {
                    goto L24;
                }
                if (hasThumbnail) goto L28;
            }
        L24:;
            if (mError != cJpegError_None) return 0;
            goto LE7;
        }
    L28:;
        v = 0;
        if ((s32)width != v) v = 0x10000;
        mHasThumbnail = hasThumbnail;
        if (width < (u32)v) {
            s32 v2 = 0;
            if ((s32)height != v2) v2 = 0x10000;
            if (height < (u32)v2) {
                if (sampling == cJpegSampling_Yuv444) {
                    if ((s32)((width | height) & 7) != 0) goto LE4;
                } else if (sampling == cJpegSampling_Yuv420) {
                    if ((s32)((width | height) & 0xF) != 0) goto LE4;
                } else if (sampling != cJpegSampling_Yuv422 || (s32)(width & 0xF | height & 7) != 0) {
                    goto LE4;
                }
                if (format == cJpegPixelFormat_Yuyv422) {
                    stride &= ~1;
                } else if (format == cJpegPixelFormat_Rgb565Block8 || format == cJpegPixelFormat_Bgr888Block8 || format == cJpegPixelFormat_Abgr8888Block8) {
                    stride &= ~7;
                }
                if (stride < width) stride = width;
                void* thumbnailWork = (void*)((s32)((u8*)output + 0x3) & ~3);
                setExifTags(param, hasThumbnail);
                if (hasThumbnail) {
                    s32 thumbnailWidth = param->mThumbnailWidth;
                    JpegSampling thumbnailSampling = param->mThumbnailSampling;
                    s32 thumbnailHeight = param->mThumbnailHeight;
                    s32 v5 = thumbnailWidth;
                    s32 v6 = 0;
                    if (v5 != v6) {
                        v5 = thumbnailWidth;
                        v6 = 0x10000;
                    }
                    JpegSampling usedSampling = thumbnailSampling;
                    if ((u32)v5 < (u32)v6) {
                        s32 v8 = thumbnailHeight;
                        s32 v9 = 0;
                        if (v8 != v9) {
                            v8 = thumbnailHeight;
                            v9 = 0x10000;
                        }
                        if ((u32)v8 < (u32)v9) {
                            if (thumbnailSampling == cJpegSampling_Yuv444) {
                                if (((thumbnailWidth | thumbnailHeight) & 7) == 0) goto L67;
                            } else if (thumbnailSampling == cJpegSampling_Yuv420) {
                                if (((thumbnailWidth | thumbnailHeight) & 0xF) == 0) goto L67;
                            } else if (thumbnailSampling == cJpegSampling_Yuv422 && (thumbnailWidth & 0xF | thumbnailHeight & 7) == 0) {
                                goto L67;
                            }
                        }
                    }
                    thumbnailWidth = 0xA0;
                    thumbnailHeight = 0x78;
                    usedSampling = cJpegSampling_Yuv422;
                L67:;
                    if ((u32)(s32)((u8*)thumbnailWork + 0x89E) <= (s32)((u8*)output + outputSize)) {
                        JpegPixelFormat thumbnailFormat = format;
                        JpegPixelFormat v11 = thumbnailFormat;
                        s32 v12 = 2;
                        if (v11 != v12) {
                            v11 = thumbnailFormat;
                            v12 = 3;
                            if (v11 != v12) {
                                v11 = thumbnailFormat;
                                v12 = 4;
                                if (v11 != v12) {
                                    v11 = thumbnailFormat;
                                    v12 = 5;
                                    if (v11 != v12) {
                                        v11 = thumbnailFormat;
                                        v12 = 6;
                                        if (v11 != v12) {
                                            v11 = thumbnailFormat;
                                            v12 = 7;
                                            if (v11 != v12) {
                                                v11 = thumbnailFormat;
                                                v12 = 8;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        if (v11 == v12) thumbnailFormat = cJpegPixelFormat_Rgb565;
                        field<u8>(thumbnailWork, 0x89C) = 0xFF;
                        field<u8>(thumbnailWork, 0x89D) = 0xD8;
                        field<u8>(thumbnailWork, 0x521) = 0;
                        bool isThumbnailSetUp = ((nn::jpeg::JpegEncoder*)((u8*)thumbnailWork + 0x200))->setUp((u8*)thumbnailWork + 0x89E, (s32)((u8*)output + outputSize - (s32)thumbnailWork - 0x89E), thumbnailWork, thumbnailWidth, thumbnailHeight, quality >= 0x46 ? 0x46 : (s32)quality, usedSampling, thumbnailFormat, 16, param);
                        s32 thumbnailEncoder = ((s32)((u8*)output + 0x3) & ~3) + 0x500;
                        if (isThumbnailSetUp) {
                            field<s32>(thumbnailWork, 0x52C) = field<s32>(thumbnailWork, 0x500);
                            void* sReadShrunkMcuFunctions2 = sReadShrunkMcuFunctions[format];
                            field<s32>(thumbnailWork, 0x500) = (s32)sReadShrunkMcuFunctions2;
                            if (sReadShrunkMcuFunctions2) {
                                field<s32>(thumbnailWork, 0x530) = (s32)thumbnailWork;
                                field<s32>(thumbnailWork, 0x534) = (s32)picture;
                                field<u16>(thumbnailEncoder, 0x38) = width;
                                field<u16>(thumbnailEncoder, 0x3A) = height;
                                field<s32>(thumbnailWork, 0x53C) = stride;
                                s32 encodedSize = ((nn::jpeg::JpegEncoder*)((u8*)thumbnailWork + 0x200))->encode();
                                if (encodedSize != 0) {
                                    s32 thumbnailSize = encodedSize + 2;
                                    if ((thumbnailSize & 1) != 0) {
                                        if ((u32)(s32)((u8*)thumbnailWork + thumbnailSize + 0x89D) > (s32)((u8*)output + outputSize)) goto LF8;
                                        field<u8>(thumbnailWork, thumbnailSize + 0x89C) = 0;
                                        thumbnailSize++;
                                    }
                                    s32 exifSize = calcExifSize();
                                    mThumbnailPosition = exifSize;
                                    mThumbnailSize = thumbnailSize;
                                    memmove((u8*)output + exifSize + 0x4, (u8*)thumbnailWork + 0x89C, thumbnailSize);
                                    goto LC4;
                                }
                            }
                        }
                        JpegError error = mError;
                        errorCode = field<s8>(thumbnailEncoder, 0x24);
                        if (errorCode == 0) errorCode = -0x7F;
                        if (error == cJpegError_None) goto LFC;
                        return 0;
                    }
                LF8:;
                    if (mError != cJpegError_None) return 0;
                    errorCode = -9;
                    goto LFC;
                }
            LC4:;
                bool isSetUp = setUp(output, outputSize, picture, width, height, quality, sampling, format, stride, param);
                if (!isSetUp || !writeExif()) return 0;
                if (!mIsMpo) return encode();
                return mSize;
            }
        }
    LE4:;
        if (mError != cJpegError_None) return 0;
    LE7:;
        mError = cJpegError_InvalidArgument;
        return 0;
    }
    if (mError != cJpegError_None) return 0;
    errorCode = -3;
LFC:;
    mError = (JpegError)errorCode;
    return 0;
}
