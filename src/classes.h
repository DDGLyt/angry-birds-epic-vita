#pragma once
#include "base.h"
struct S_ComponentPair {
    Obj* component{};
};
inline void rd(Rd&r,S_ComponentPair&v){rd(r,v.component);}
template<class F> void refs(S_ComponentPair&v,F&f){refs(v.component,f);}
struct N_GameObject {
    std::vector<S_ComponentPair> m_Component;
    u32 m_Layer{};
    std::string m_Name;
    u16 m_Tag{};
    u8 m_IsActive{};
};
inline void rd(Rd&r,N_GameObject&v){rd(r,v.m_Component);r.al();rd(r,v.m_Layer);rd(r,v.m_Name);r.al();rd(r,v.m_Tag);rd(r,v.m_IsActive);}
template<class F> void refs(N_GameObject&v,F&f){refs(v.m_Component,f);}
struct N_Transform {
    Obj* m_GameObject{};
    Q4 m_LocalRotation{};
    V3 m_LocalPosition{};
    V3 m_LocalScale{};
    std::vector<Obj*> m_Children;
    Obj* m_Father{};
};
inline void rd(Rd&r,N_Transform&v){rd(r,v.m_GameObject);rd(r,v.m_LocalRotation);rd(r,v.m_LocalPosition);rd(r,v.m_LocalScale);r.al();rd(r,v.m_Children);r.al();rd(r,v.m_Father);}
template<class F> void refs(N_Transform&v,F&f){refs(v.m_GameObject,f);refs(v.m_Children,f);refs(v.m_Father,f);}
struct S_Rectf {
    float x{};
    float y{};
    float width{};
    float height{};
};
inline void rd(Rd&r,S_Rectf&v){rd(r,v.x);rd(r,v.y);rd(r,v.width);rd(r,v.height);}
template<class F> void refs(S_Rectf&,F&){}
struct S_BitField {
    u32 m_Bits{};
};
inline void rd(Rd&r,S_BitField&v){rd(r,v.m_Bits);}
template<class F> void refs(S_BitField&,F&){}
struct N_Camera {
    Obj* m_GameObject{};
    u8 m_Enabled{};
    u32 m_ClearFlags{};
    Col m_BackGroundColor{};
    i32 m_projectionMatrixMode{};
    i32 m_GateFitMode{};
    i32 m_Iso{};
    float m_ShutterSpeed{};
    float m_Aperture{};
    float m_FocusDistance{};
    float m_FocalLength{};
    i32 m_BladeCount{};
    V2 m_Curvature{};
    float m_BarrelClipping{};
    float m_Anamorphism{};
    V2 m_SensorSize{};
    V2 m_LensShift{};
    S_Rectf m_NormalizedViewPortRect;
    float near_clip_plane{};
    float far_clip_plane{};
    float field_of_view{};
    u8 orthographic{};
    float orthographic_size{};
    float m_Depth{};
    S_BitField m_CullingMask;
    i32 m_RenderingPath{};
    Obj* m_TargetTexture{};
    i32 m_TargetDisplay{};
    i32 m_TargetEye{};
    u8 m_HDR{};
    u8 m_AllowMSAA{};
    u8 m_AllowDynamicResolution{};
    u8 m_ForceIntoRT{};
    u8 m_OcclusionCulling{};
    float m_StereoConvergence{};
    float m_StereoSeparation{};
};
inline void rd(Rd&r,N_Camera&v){rd(r,v.m_GameObject);rd(r,v.m_Enabled);r.al();rd(r,v.m_ClearFlags);rd(r,v.m_BackGroundColor);rd(r,v.m_projectionMatrixMode);rd(r,v.m_GateFitMode);r.al();rd(r,v.m_Iso);rd(r,v.m_ShutterSpeed);rd(r,v.m_Aperture);rd(r,v.m_FocusDistance);rd(r,v.m_FocalLength);rd(r,v.m_BladeCount);rd(r,v.m_Curvature);rd(r,v.m_BarrelClipping);rd(r,v.m_Anamorphism);rd(r,v.m_SensorSize);rd(r,v.m_LensShift);rd(r,v.m_NormalizedViewPortRect);rd(r,v.near_clip_plane);rd(r,v.far_clip_plane);rd(r,v.field_of_view);rd(r,v.orthographic);r.al();rd(r,v.orthographic_size);rd(r,v.m_Depth);rd(r,v.m_CullingMask);rd(r,v.m_RenderingPath);rd(r,v.m_TargetTexture);rd(r,v.m_TargetDisplay);rd(r,v.m_TargetEye);rd(r,v.m_HDR);rd(r,v.m_AllowMSAA);rd(r,v.m_AllowDynamicResolution);rd(r,v.m_ForceIntoRT);rd(r,v.m_OcclusionCulling);r.al();rd(r,v.m_StereoConvergence);rd(r,v.m_StereoSeparation);}
template<class F> void refs(N_Camera&v,F&f){refs(v.m_GameObject,f);refs(v.m_TargetTexture,f);}
struct S_pair {
    std::string first;
    std::string second;
};
inline void rd(Rd&r,S_pair&v){rd(r,v.first);r.al();rd(r,v.second);r.al();}
template<class F> void refs(S_pair&,F&){}
struct S_UnityTexEnv {
    Obj* m_Texture{};
    V2 m_Scale{};
    V2 m_Offset{};
};
inline void rd(Rd&r,S_UnityTexEnv&v){rd(r,v.m_Texture);rd(r,v.m_Scale);rd(r,v.m_Offset);}
template<class F> void refs(S_UnityTexEnv&v,F&f){refs(v.m_Texture,f);}
struct S_pair2 {
    std::string first;
    S_UnityTexEnv second;
};
inline void rd(Rd&r,S_pair2&v){rd(r,v.first);r.al();rd(r,v.second);}
template<class F> void refs(S_pair2&v,F&f){refs(v.second,f);}
struct S_pair3 {
    std::string first;
    i32 second{};
};
inline void rd(Rd&r,S_pair3&v){rd(r,v.first);r.al();rd(r,v.second);}
template<class F> void refs(S_pair3&,F&){}
struct S_pair4 {
    std::string first;
    float second{};
};
inline void rd(Rd&r,S_pair4&v){rd(r,v.first);r.al();rd(r,v.second);}
template<class F> void refs(S_pair4&,F&){}
struct S_pair5 {
    std::string first;
    Col second{};
};
inline void rd(Rd&r,S_pair5&v){rd(r,v.first);r.al();rd(r,v.second);}
template<class F> void refs(S_pair5&,F&){}
struct S_UnityPropertySheet {
    std::vector<S_pair2> m_TexEnvs;
    std::vector<S_pair3> m_Ints;
    std::vector<S_pair4> m_Floats;
    std::vector<S_pair5> m_Colors;
};
inline void rd(Rd&r,S_UnityPropertySheet&v){rd(r,v.m_TexEnvs);rd(r,v.m_Ints);rd(r,v.m_Floats);rd(r,v.m_Colors);}
template<class F> void refs(S_UnityPropertySheet&v,F&f){refs(v.m_TexEnvs,f);}
struct S_BuildTextureStackReference {
    std::string groupName;
    std::string itemName;
};
inline void rd(Rd&r,S_BuildTextureStackReference&v){rd(r,v.groupName);r.al();rd(r,v.itemName);r.al();}
template<class F> void refs(S_BuildTextureStackReference&,F&){}
struct N_Material {
    std::string m_Name;
    Obj* m_Shader{};
    std::vector<std::string> m_ValidKeywords;
    std::vector<std::string> m_InvalidKeywords;
    u32 m_LightmapFlags{};
    u8 m_EnableInstancingVariants{};
    u8 m_DoubleSidedGI{};
    i32 m_CustomRenderQueue{};
    std::vector<S_pair> stringTagMap;
    std::vector<std::string> disabledShaderPasses;
    S_UnityPropertySheet m_SavedProperties;
    std::vector<S_BuildTextureStackReference> m_BuildTextureStacks;
};
inline void rd(Rd&r,N_Material&v){rd(r,v.m_Name);r.al();rd(r,v.m_Shader);rd(r,v.m_ValidKeywords);r.al();rd(r,v.m_InvalidKeywords);r.al();rd(r,v.m_LightmapFlags);rd(r,v.m_EnableInstancingVariants);rd(r,v.m_DoubleSidedGI);r.al();rd(r,v.m_CustomRenderQueue);rd(r,v.stringTagMap);rd(r,v.disabledShaderPasses);r.al();rd(r,v.m_SavedProperties);rd(r,v.m_BuildTextureStacks);r.al();}
template<class F> void refs(N_Material&v,F&f){refs(v.m_Shader,f);refs(v.m_SavedProperties,f);}
struct S_StaticBatchInfo {
    u16 firstSubMesh{};
    u16 subMeshCount{};
};
inline void rd(Rd&r,S_StaticBatchInfo&v){rd(r,v.firstSubMesh);rd(r,v.subMeshCount);}
template<class F> void refs(S_StaticBatchInfo&,F&){}
struct N_MeshRenderer {
    Obj* m_GameObject{};
    u8 m_Enabled{};
    u8 m_CastShadows{};
    u8 m_ReceiveShadows{};
    u8 m_DynamicOccludee{};
    u8 m_StaticShadowCaster{};
    u8 m_MotionVectors{};
    u8 m_LightProbeUsage{};
    u8 m_ReflectionProbeUsage{};
    u8 m_RayTracingMode{};
    u8 m_RayTraceProcedural{};
    u8 m_RayTracingAccelStructBuildFlagsOverride{};
    u8 m_RayTracingAccelStructBuildFlags{};
    u8 m_SmallMeshCulling{};
    i16 m_ForceMeshLod{};
    float m_MeshLodSelectionBias{};
    u32 m_RenderingLayerMask{};
    i32 m_RendererPriority{};
    u16 m_LightmapIndex{};
    u16 m_LightmapIndexDynamic{};
    V4 m_LightmapTilingOffset{};
    V4 m_LightmapTilingOffsetDynamic{};
    std::vector<Obj*> m_Materials;
    S_StaticBatchInfo m_StaticBatchInfo;
    Obj* m_StaticBatchRoot{};
    Obj* m_ProbeAnchor{};
    Obj* m_LightProbeVolumeOverride{};
    i32 m_SortingLayerID{};
    i16 m_SortingLayer{};
    i16 m_SortingOrder{};
    i32 m_MaskInteraction{};
    Obj* m_AdditionalVertexStreams{};
    Obj* m_EnlightenVertexStream{};
};
inline void rd(Rd&r,N_MeshRenderer&v){rd(r,v.m_GameObject);rd(r,v.m_Enabled);rd(r,v.m_CastShadows);rd(r,v.m_ReceiveShadows);rd(r,v.m_DynamicOccludee);rd(r,v.m_StaticShadowCaster);rd(r,v.m_MotionVectors);rd(r,v.m_LightProbeUsage);rd(r,v.m_ReflectionProbeUsage);rd(r,v.m_RayTracingMode);rd(r,v.m_RayTraceProcedural);rd(r,v.m_RayTracingAccelStructBuildFlagsOverride);rd(r,v.m_RayTracingAccelStructBuildFlags);rd(r,v.m_SmallMeshCulling);r.al();rd(r,v.m_ForceMeshLod);r.al();rd(r,v.m_MeshLodSelectionBias);rd(r,v.m_RenderingLayerMask);rd(r,v.m_RendererPriority);rd(r,v.m_LightmapIndex);rd(r,v.m_LightmapIndexDynamic);rd(r,v.m_LightmapTilingOffset);rd(r,v.m_LightmapTilingOffsetDynamic);rd(r,v.m_Materials);r.al();rd(r,v.m_StaticBatchInfo);rd(r,v.m_StaticBatchRoot);rd(r,v.m_ProbeAnchor);rd(r,v.m_LightProbeVolumeOverride);r.al();rd(r,v.m_SortingLayerID);rd(r,v.m_SortingLayer);rd(r,v.m_SortingOrder);r.al();rd(r,v.m_MaskInteraction);r.al();rd(r,v.m_AdditionalVertexStreams);rd(r,v.m_EnlightenVertexStream);}
template<class F> void refs(N_MeshRenderer&v,F&f){refs(v.m_GameObject,f);refs(v.m_Materials,f);refs(v.m_StaticBatchRoot,f);refs(v.m_ProbeAnchor,f);refs(v.m_LightProbeVolumeOverride,f);refs(v.m_AdditionalVertexStreams,f);refs(v.m_EnlightenVertexStream,f);}
struct S_GLTextureSettings {
    i32 m_FilterMode{};
    i32 m_Aniso{};
    float m_MipBias{};
    i32 m_WrapU{};
    i32 m_WrapV{};
    i32 m_WrapW{};
};
inline void rd(Rd&r,S_GLTextureSettings&v){rd(r,v.m_FilterMode);rd(r,v.m_Aniso);rd(r,v.m_MipBias);rd(r,v.m_WrapU);rd(r,v.m_WrapV);rd(r,v.m_WrapW);}
template<class F> void refs(S_GLTextureSettings&,F&){}
struct S_StreamingInfo {
    u64 offset{};
    u32 size{};
    std::string path;
};
inline void rd(Rd&r,S_StreamingInfo&v){rd(r,v.offset);rd(r,v.size);rd(r,v.path);r.al();}
template<class F> void refs(S_StreamingInfo&,F&){}
struct N_Texture2D {
    std::string m_Name;
    u8 m_IsAlphaChannelOptional{};
    i32 m_Width{};
    i32 m_Height{};
    u32 m_CompleteImageSize{};
    i32 m_MipsStripped{};
    i32 m_TextureFormat{};
    i32 m_MipCount{};
    u8 m_IsReadable{};
    u8 m_IsPreProcessed{};
    u8 m_IgnoreMipmapLimit{};
    std::string m_MipmapLimitGroupName;
    u8 m_StreamingMipmaps{};
    i32 m_StreamingMipmapsPriority{};
    i32 m_ImageCount{};
    i32 m_TextureDimension{};
    S_GLTextureSettings m_TextureSettings;
    i32 m_LightmapFormat{};
    i32 m_ColorSpace{};
    std::vector<u8> m_PlatformBlob;
    std::vector<u8> image_data;
    S_StreamingInfo m_StreamData;
};
inline void rd(Rd&r,N_Texture2D&v){rd(r,v.m_Name);r.al();rd(r,v.m_IsAlphaChannelOptional);r.al();rd(r,v.m_Width);rd(r,v.m_Height);rd(r,v.m_CompleteImageSize);rd(r,v.m_MipsStripped);rd(r,v.m_TextureFormat);rd(r,v.m_MipCount);rd(r,v.m_IsReadable);rd(r,v.m_IsPreProcessed);rd(r,v.m_IgnoreMipmapLimit);r.al();rd(r,v.m_MipmapLimitGroupName);r.al();rd(r,v.m_StreamingMipmaps);r.al();rd(r,v.m_StreamingMipmapsPriority);r.al();rd(r,v.m_ImageCount);rd(r,v.m_TextureDimension);rd(r,v.m_TextureSettings);rd(r,v.m_LightmapFormat);rd(r,v.m_ColorSpace);rd(r,v.m_PlatformBlob);r.al();rd(r,v.image_data);r.al();rd(r,v.m_StreamData);}
template<class F> void refs(N_Texture2D&,F&){}
struct N_MeshFilter {
    Obj* m_GameObject{};
    Obj* m_Mesh{};
};
inline void rd(Rd&r,N_MeshFilter&v){rd(r,v.m_GameObject);rd(r,v.m_Mesh);}
template<class F> void refs(N_MeshFilter&v,F&f){refs(v.m_GameObject,f);refs(v.m_Mesh,f);}
struct S_AABB {
    V3 m_Center{};
    V3 m_Extent{};
};
inline void rd(Rd&r,S_AABB&v){rd(r,v.m_Center);rd(r,v.m_Extent);}
template<class F> void refs(S_AABB&,F&){}
struct S_SubMesh {
    u32 firstByte{};
    u32 indexCount{};
    i32 topology{};
    u32 baseVertex{};
    u32 firstVertex{};
    u32 vertexCount{};
    S_AABB localAABB;
};
inline void rd(Rd&r,S_SubMesh&v){rd(r,v.firstByte);rd(r,v.indexCount);rd(r,v.topology);rd(r,v.baseVertex);rd(r,v.firstVertex);rd(r,v.vertexCount);rd(r,v.localAABB);}
template<class F> void refs(S_SubMesh&,F&){}
struct S_BlendShapeVertex {
    V3 vertex{};
    V3 normal{};
    V3 tangent{};
    u32 index{};
};
inline void rd(Rd&r,S_BlendShapeVertex&v){rd(r,v.vertex);rd(r,v.normal);rd(r,v.tangent);rd(r,v.index);}
template<class F> void refs(S_BlendShapeVertex&,F&){}
struct S_MeshBlendShape {
    u32 firstVertex{};
    u32 vertexCount{};
    u8 hasNormals{};
    u8 hasTangents{};
};
inline void rd(Rd&r,S_MeshBlendShape&v){rd(r,v.firstVertex);rd(r,v.vertexCount);rd(r,v.hasNormals);rd(r,v.hasTangents);r.al();}
template<class F> void refs(S_MeshBlendShape&,F&){}
struct S_MeshBlendShapeChannel {
    std::string name;
    u32 nameHash{};
    i32 frameIndex{};
    i32 frameCount{};
};
inline void rd(Rd&r,S_MeshBlendShapeChannel&v){rd(r,v.name);r.al();rd(r,v.nameHash);rd(r,v.frameIndex);rd(r,v.frameCount);}
template<class F> void refs(S_MeshBlendShapeChannel&,F&){}
struct S_BlendShapeData {
    std::vector<S_BlendShapeVertex> vertices;
    std::vector<S_MeshBlendShape> shapes;
    std::vector<S_MeshBlendShapeChannel> channels;
    std::vector<float> fullWeights;
};
inline void rd(Rd&r,S_BlendShapeData&v){rd(r,v.vertices);r.al();rd(r,v.shapes);r.al();rd(r,v.channels);r.al();rd(r,v.fullWeights);r.al();}
template<class F> void refs(S_BlendShapeData&,F&){}
struct S_MinMaxAABB {
    V3 m_Min{};
    V3 m_Max{};
};
inline void rd(Rd&r,S_MinMaxAABB&v){rd(r,v.m_Min);rd(r,v.m_Max);}
template<class F> void refs(S_MinMaxAABB&,F&){}
struct S_VariableBoneCountWeights {
    std::vector<u32> m_Data;
};
inline void rd(Rd&r,S_VariableBoneCountWeights&v){rd(r,v.m_Data);r.al();}
template<class F> void refs(S_VariableBoneCountWeights&,F&){}
struct S_ChannelInfo {
    u8 stream{};
    u8 offset{};
    u8 format{};
    u8 dimension{};
};
inline void rd(Rd&r,S_ChannelInfo&v){rd(r,v.stream);rd(r,v.offset);rd(r,v.format);rd(r,v.dimension);}
template<class F> void refs(S_ChannelInfo&,F&){}
struct S_VertexData {
    u32 m_VertexCount{};
    std::vector<S_ChannelInfo> m_Channels;
    std::vector<u8> m_DataSize;
};
inline void rd(Rd&r,S_VertexData&v){rd(r,v.m_VertexCount);rd(r,v.m_Channels);r.al();rd(r,v.m_DataSize);r.al();}
template<class F> void refs(S_VertexData&,F&){}
struct S_PackedBitVector {
    u32 m_NumItems{};
    float m_Range{};
    float m_Start{};
    std::vector<u8> m_Data;
    u8 m_BitSize{};
};
inline void rd(Rd&r,S_PackedBitVector&v){rd(r,v.m_NumItems);rd(r,v.m_Range);rd(r,v.m_Start);rd(r,v.m_Data);r.al();rd(r,v.m_BitSize);r.al();}
template<class F> void refs(S_PackedBitVector&,F&){}
struct S_PackedBitVector2 {
    u32 m_NumItems{};
    std::vector<u8> m_Data;
    u8 m_BitSize{};
};
inline void rd(Rd&r,S_PackedBitVector2&v){rd(r,v.m_NumItems);rd(r,v.m_Data);r.al();rd(r,v.m_BitSize);r.al();}
template<class F> void refs(S_PackedBitVector2&,F&){}
struct S_CompressedMesh {
    S_PackedBitVector m_Vertices;
    S_PackedBitVector m_UV;
    S_PackedBitVector m_Normals;
    S_PackedBitVector m_Tangents;
    S_PackedBitVector2 m_Weights;
    S_PackedBitVector2 m_NormalSigns;
    S_PackedBitVector2 m_TangentSigns;
    S_PackedBitVector m_FloatColors;
    S_PackedBitVector2 m_BoneIndices;
    S_PackedBitVector2 m_Triangles;
    u32 m_UVInfo{};
};
inline void rd(Rd&r,S_CompressedMesh&v){rd(r,v.m_Vertices);rd(r,v.m_UV);rd(r,v.m_Normals);rd(r,v.m_Tangents);rd(r,v.m_Weights);rd(r,v.m_NormalSigns);rd(r,v.m_TangentSigns);rd(r,v.m_FloatColors);rd(r,v.m_BoneIndices);rd(r,v.m_Triangles);rd(r,v.m_UVInfo);}
template<class F> void refs(S_CompressedMesh&,F&){}
struct S_LodSelectionCurve {
    float m_LodSlope{};
    float m_LodBias{};
};
inline void rd(Rd&r,S_LodSelectionCurve&v){rd(r,v.m_LodSlope);rd(r,v.m_LodBias);r.al();}
template<class F> void refs(S_LodSelectionCurve&,F&){}
struct S_MeshLodRange {
    u32 m_IndexStart{};
    u32 m_IndexCount{};
};
inline void rd(Rd&r,S_MeshLodRange&v){rd(r,v.m_IndexStart);rd(r,v.m_IndexCount);r.al();}
template<class F> void refs(S_MeshLodRange&,F&){}
struct S_MeshLodSubMesh {
    std::vector<S_MeshLodRange> m_Levels;
};
inline void rd(Rd&r,S_MeshLodSubMesh&v){rd(r,v.m_Levels);r.al();}
template<class F> void refs(S_MeshLodSubMesh&,F&){}
struct S_MeshLodInfo {
    S_LodSelectionCurve m_LodSelectionCurve;
    i32 m_NumLevels{};
    std::vector<S_MeshLodSubMesh> m_SubMeshes;
};
inline void rd(Rd&r,S_MeshLodInfo&v){rd(r,v.m_LodSelectionCurve);rd(r,v.m_NumLevels);r.al();rd(r,v.m_SubMeshes);r.al();}
template<class F> void refs(S_MeshLodInfo&,F&){}
struct N_Mesh {
    std::string m_Name;
    std::vector<S_SubMesh> m_SubMeshes;
    S_BlendShapeData m_Shapes;
    std::vector<M4> m_BindPose;
    std::vector<u32> m_BoneNameHashes;
    u32 m_RootBoneNameHash{};
    std::vector<S_MinMaxAABB> m_BonesAABB;
    S_VariableBoneCountWeights m_VariableBoneCountWeights;
    u8 m_MeshCompression{};
    u8 m_IsReadable{};
    u8 m_KeepVertices{};
    u8 m_KeepIndices{};
    i32 m_IndexFormat{};
    std::vector<u8> m_IndexBuffer;
    S_VertexData m_VertexData;
    S_CompressedMesh m_CompressedMesh;
    S_AABB m_LocalAABB;
    i32 m_MeshUsageFlags{};
    i32 m_CookingOptions{};
    std::vector<u8> m_BakedConvexCollisionMesh;
    std::vector<u8> m_BakedTriangleCollisionMesh;
    float m_MeshMetrics_0{};
    float m_MeshMetrics_1{};
    S_StreamingInfo m_StreamData;
    S_MeshLodInfo m_MeshLodInfo;
};
inline void rd(Rd&r,N_Mesh&v){rd(r,v.m_Name);r.al();rd(r,v.m_SubMeshes);r.al();rd(r,v.m_Shapes);rd(r,v.m_BindPose);r.al();rd(r,v.m_BoneNameHashes);r.al();rd(r,v.m_RootBoneNameHash);rd(r,v.m_BonesAABB);r.al();rd(r,v.m_VariableBoneCountWeights);rd(r,v.m_MeshCompression);rd(r,v.m_IsReadable);rd(r,v.m_KeepVertices);rd(r,v.m_KeepIndices);r.al();rd(r,v.m_IndexFormat);rd(r,v.m_IndexBuffer);r.al();rd(r,v.m_VertexData);r.al();rd(r,v.m_CompressedMesh);rd(r,v.m_LocalAABB);rd(r,v.m_MeshUsageFlags);rd(r,v.m_CookingOptions);rd(r,v.m_BakedConvexCollisionMesh);r.al();rd(r,v.m_BakedTriangleCollisionMesh);r.al();rd(r,v.m_MeshMetrics_0);rd(r,v.m_MeshMetrics_1);r.al();rd(r,v.m_StreamData);rd(r,v.m_MeshLodInfo);}
template<class F> void refs(N_Mesh&,F&){}
struct S_SerializedTextureProperty {
    std::string m_DefaultName;
    i32 m_TexDim{};
};
inline void rd(Rd&r,S_SerializedTextureProperty&v){rd(r,v.m_DefaultName);r.al();rd(r,v.m_TexDim);}
template<class F> void refs(S_SerializedTextureProperty&,F&){}
struct S_SerializedProperty {
    std::string m_Name;
    std::string m_Description;
    std::vector<std::string> m_Attributes;
    i32 m_Type{};
    u32 m_Flags{};
    float m_DefValue_0{};
    float m_DefValue_1{};
    float m_DefValue_2{};
    float m_DefValue_3{};
    S_SerializedTextureProperty m_DefTexture;
};
inline void rd(Rd&r,S_SerializedProperty&v){rd(r,v.m_Name);r.al();rd(r,v.m_Description);r.al();rd(r,v.m_Attributes);r.al();rd(r,v.m_Type);rd(r,v.m_Flags);rd(r,v.m_DefValue_0);rd(r,v.m_DefValue_1);rd(r,v.m_DefValue_2);rd(r,v.m_DefValue_3);rd(r,v.m_DefTexture);}
template<class F> void refs(S_SerializedProperty&,F&){}
struct S_SerializedProperties {
    std::vector<S_SerializedProperty> m_Props;
};
inline void rd(Rd&r,S_SerializedProperties&v){rd(r,v.m_Props);r.al();}
template<class F> void refs(S_SerializedProperties&,F&){}
struct S_SerializedShaderFloatValue {
    float val{};
    std::string name;
};
inline void rd(Rd&r,S_SerializedShaderFloatValue&v){rd(r,v.val);rd(r,v.name);r.al();}
template<class F> void refs(S_SerializedShaderFloatValue&,F&){}
struct S_SerializedShaderRTBlendState {
    S_SerializedShaderFloatValue srcBlend;
    S_SerializedShaderFloatValue destBlend;
    S_SerializedShaderFloatValue srcBlendAlpha;
    S_SerializedShaderFloatValue destBlendAlpha;
    S_SerializedShaderFloatValue blendOp;
    S_SerializedShaderFloatValue blendOpAlpha;
    S_SerializedShaderFloatValue colMask;
};
inline void rd(Rd&r,S_SerializedShaderRTBlendState&v){rd(r,v.srcBlend);rd(r,v.destBlend);rd(r,v.srcBlendAlpha);rd(r,v.destBlendAlpha);rd(r,v.blendOp);rd(r,v.blendOpAlpha);rd(r,v.colMask);}
template<class F> void refs(S_SerializedShaderRTBlendState&,F&){}
struct S_SerializedStencilOp {
    S_SerializedShaderFloatValue pass;
    S_SerializedShaderFloatValue fail;
    S_SerializedShaderFloatValue zFail;
    S_SerializedShaderFloatValue comp;
};
inline void rd(Rd&r,S_SerializedStencilOp&v){rd(r,v.pass);rd(r,v.fail);rd(r,v.zFail);rd(r,v.comp);}
template<class F> void refs(S_SerializedStencilOp&,F&){}
struct S_SerializedShaderVectorValue {
    S_SerializedShaderFloatValue x;
    S_SerializedShaderFloatValue y;
    S_SerializedShaderFloatValue z;
    S_SerializedShaderFloatValue w;
    std::string name;
};
inline void rd(Rd&r,S_SerializedShaderVectorValue&v){rd(r,v.x);rd(r,v.y);rd(r,v.z);rd(r,v.w);rd(r,v.name);r.al();}
template<class F> void refs(S_SerializedShaderVectorValue&,F&){}
struct S_SerializedTagMap {
    std::vector<S_pair> tags;
};
inline void rd(Rd&r,S_SerializedTagMap&v){rd(r,v.tags);}
template<class F> void refs(S_SerializedTagMap&,F&){}
struct S_SerializedShaderState {
    std::string m_Name;
    S_SerializedShaderRTBlendState rtBlend0;
    S_SerializedShaderRTBlendState rtBlend1;
    S_SerializedShaderRTBlendState rtBlend2;
    S_SerializedShaderRTBlendState rtBlend3;
    S_SerializedShaderRTBlendState rtBlend4;
    S_SerializedShaderRTBlendState rtBlend5;
    S_SerializedShaderRTBlendState rtBlend6;
    S_SerializedShaderRTBlendState rtBlend7;
    u8 rtSeparateBlend{};
    S_SerializedShaderFloatValue zClip;
    S_SerializedShaderFloatValue zTest;
    S_SerializedShaderFloatValue zWrite;
    S_SerializedShaderFloatValue culling;
    S_SerializedShaderFloatValue conservative;
    S_SerializedShaderFloatValue offsetFactor;
    S_SerializedShaderFloatValue offsetUnits;
    S_SerializedShaderFloatValue alphaToMask;
    S_SerializedStencilOp stencilOp;
    S_SerializedStencilOp stencilOpFront;
    S_SerializedStencilOp stencilOpBack;
    S_SerializedShaderFloatValue stencilReadMask;
    S_SerializedShaderFloatValue stencilWriteMask;
    S_SerializedShaderFloatValue stencilRef;
    S_SerializedShaderFloatValue fogStart;
    S_SerializedShaderFloatValue fogEnd;
    S_SerializedShaderFloatValue fogDensity;
    S_SerializedShaderVectorValue fogColor;
    i32 fogMode{};
    i32 gpuProgramID{};
    S_SerializedTagMap m_Tags;
    i32 m_LOD{};
    u8 lighting{};
};
inline void rd(Rd&r,S_SerializedShaderState&v){rd(r,v.m_Name);r.al();rd(r,v.rtBlend0);rd(r,v.rtBlend1);rd(r,v.rtBlend2);rd(r,v.rtBlend3);rd(r,v.rtBlend4);rd(r,v.rtBlend5);rd(r,v.rtBlend6);rd(r,v.rtBlend7);rd(r,v.rtSeparateBlend);r.al();rd(r,v.zClip);rd(r,v.zTest);rd(r,v.zWrite);rd(r,v.culling);rd(r,v.conservative);rd(r,v.offsetFactor);rd(r,v.offsetUnits);rd(r,v.alphaToMask);rd(r,v.stencilOp);rd(r,v.stencilOpFront);rd(r,v.stencilOpBack);rd(r,v.stencilReadMask);rd(r,v.stencilWriteMask);rd(r,v.stencilRef);rd(r,v.fogStart);rd(r,v.fogEnd);rd(r,v.fogDensity);rd(r,v.fogColor);rd(r,v.fogMode);rd(r,v.gpuProgramID);rd(r,v.m_Tags);rd(r,v.m_LOD);rd(r,v.lighting);r.al();}
template<class F> void refs(S_SerializedShaderState&,F&){}
struct S_ShaderBindChannel {
    i8 source{};
    i8 target{};
};
inline void rd(Rd&r,S_ShaderBindChannel&v){rd(r,v.source);rd(r,v.target);}
template<class F> void refs(S_ShaderBindChannel&,F&){}
struct S_ParserBindChannels {
    std::vector<S_ShaderBindChannel> m_Channels;
    i32 m_SourceMap{};
};
inline void rd(Rd&r,S_ParserBindChannels&v){rd(r,v.m_Channels);r.al();rd(r,v.m_SourceMap);}
template<class F> void refs(S_ParserBindChannels&,F&){}
struct S_VectorParameter {
    i32 m_NameIndex{};
    i32 m_Index{};
    i32 m_ArraySize{};
    i8 m_Type{};
    i8 m_Dim{};
};
inline void rd(Rd&r,S_VectorParameter&v){rd(r,v.m_NameIndex);rd(r,v.m_Index);rd(r,v.m_ArraySize);rd(r,v.m_Type);rd(r,v.m_Dim);r.al();}
template<class F> void refs(S_VectorParameter&,F&){}
struct S_MatrixParameter {
    i32 m_NameIndex{};
    i32 m_Index{};
    i32 m_ArraySize{};
    i8 m_Type{};
    i8 m_RowCount{};
};
inline void rd(Rd&r,S_MatrixParameter&v){rd(r,v.m_NameIndex);rd(r,v.m_Index);rd(r,v.m_ArraySize);rd(r,v.m_Type);rd(r,v.m_RowCount);r.al();}
template<class F> void refs(S_MatrixParameter&,F&){}
struct S_TextureParameter {
    i32 m_NameIndex{};
    i32 m_Index{};
    i32 m_SamplerIndex{};
    u8 m_MultiSampled{};
    i8 m_Dim{};
};
inline void rd(Rd&r,S_TextureParameter&v){rd(r,v.m_NameIndex);rd(r,v.m_Index);rd(r,v.m_SamplerIndex);rd(r,v.m_MultiSampled);rd(r,v.m_Dim);r.al();}
template<class F> void refs(S_TextureParameter&,F&){}
struct S_BufferBinding {
    i32 m_NameIndex{};
    i32 m_Index{};
    i32 m_ArraySize{};
};
inline void rd(Rd&r,S_BufferBinding&v){rd(r,v.m_NameIndex);rd(r,v.m_Index);rd(r,v.m_ArraySize);}
template<class F> void refs(S_BufferBinding&,F&){}
struct S_StructParameter {
    i32 m_NameIndex{};
    i32 m_Index{};
    i32 m_ArraySize{};
    i32 m_StructSize{};
    std::vector<S_VectorParameter> m_VectorMembers;
    std::vector<S_MatrixParameter> m_MatrixMembers;
};
inline void rd(Rd&r,S_StructParameter&v){rd(r,v.m_NameIndex);rd(r,v.m_Index);rd(r,v.m_ArraySize);rd(r,v.m_StructSize);rd(r,v.m_VectorMembers);r.al();rd(r,v.m_MatrixMembers);r.al();}
template<class F> void refs(S_StructParameter&,F&){}
struct S_ConstantBuffer {
    i32 m_NameIndex{};
    std::vector<S_MatrixParameter> m_MatrixParams;
    std::vector<S_VectorParameter> m_VectorParams;
    std::vector<S_StructParameter> m_StructParams;
    i32 m_Size{};
    u8 m_IsPartialCB{};
};
inline void rd(Rd&r,S_ConstantBuffer&v){rd(r,v.m_NameIndex);rd(r,v.m_MatrixParams);r.al();rd(r,v.m_VectorParams);r.al();rd(r,v.m_StructParams);r.al();rd(r,v.m_Size);rd(r,v.m_IsPartialCB);r.al();}
template<class F> void refs(S_ConstantBuffer&,F&){}
struct S_UAVParameter {
    i32 m_NameIndex{};
    i32 m_Index{};
    i32 m_OriginalIndex{};
};
inline void rd(Rd&r,S_UAVParameter&v){rd(r,v.m_NameIndex);rd(r,v.m_Index);rd(r,v.m_OriginalIndex);}
template<class F> void refs(S_UAVParameter&,F&){}
struct S_SamplerParameter {
    u32 sampler{};
    i32 bindPoint{};
};
inline void rd(Rd&r,S_SamplerParameter&v){rd(r,v.sampler);rd(r,v.bindPoint);}
template<class F> void refs(S_SamplerParameter&,F&){}
struct S_SerializedProgramParameters {
    std::vector<S_VectorParameter> m_VectorParams;
    std::vector<S_MatrixParameter> m_MatrixParams;
    std::vector<S_TextureParameter> m_TextureParams;
    std::vector<S_BufferBinding> m_BufferParams;
    std::vector<S_ConstantBuffer> m_ConstantBuffers;
    std::vector<S_BufferBinding> m_ConstantBufferBindings;
    std::vector<S_UAVParameter> m_UAVParams;
    std::vector<S_SamplerParameter> m_Samplers;
};
inline void rd(Rd&r,S_SerializedProgramParameters&v){rd(r,v.m_VectorParams);r.al();rd(r,v.m_MatrixParams);r.al();rd(r,v.m_TextureParams);r.al();rd(r,v.m_BufferParams);r.al();rd(r,v.m_ConstantBuffers);r.al();rd(r,v.m_ConstantBufferBindings);r.al();rd(r,v.m_UAVParams);r.al();rd(r,v.m_Samplers);r.al();}
template<class F> void refs(S_SerializedProgramParameters&,F&){}
struct S_SerializedSubProgram {
    u32 m_BlobIndex{};
    S_ParserBindChannels m_Channels;
    std::vector<u16> m_KeywordIndices;
    i8 m_ShaderHardwareTier{};
    i8 m_GpuProgramType{};
    S_SerializedProgramParameters m_Parameters;
    i64 m_ShaderRequirements{};
};
inline void rd(Rd&r,S_SerializedSubProgram&v){rd(r,v.m_BlobIndex);rd(r,v.m_Channels);rd(r,v.m_KeywordIndices);r.al();rd(r,v.m_ShaderHardwareTier);rd(r,v.m_GpuProgramType);r.al();rd(r,v.m_Parameters);rd(r,v.m_ShaderRequirements);}
template<class F> void refs(S_SerializedSubProgram&,F&){}
struct S_SerializedPlayerSubProgram {
    u32 m_BlobIndex{};
    std::vector<u16> m_KeywordIndices;
    i64 m_ShaderRequirements{};
    i8 m_GpuProgramType{};
};
inline void rd(Rd&r,S_SerializedPlayerSubProgram&v){rd(r,v.m_BlobIndex);rd(r,v.m_KeywordIndices);r.al();rd(r,v.m_ShaderRequirements);rd(r,v.m_GpuProgramType);r.al();}
template<class F> void refs(S_SerializedPlayerSubProgram&,F&){}
struct S_SerializedProgram {
    std::vector<S_SerializedSubProgram> m_SubPrograms;
    std::vector<std::vector<S_SerializedPlayerSubProgram>> m_PlayerSubPrograms;
    std::vector<std::vector<u32>> m_ParameterBlobIndices;
    S_SerializedProgramParameters m_CommonParameters;
    std::vector<u16> m_SerializedKeywordStateMask;
};
inline void rd(Rd&r,S_SerializedProgram&v){rd(r,v.m_SubPrograms);r.al();rd(r,v.m_PlayerSubPrograms);r.al();rd(r,v.m_ParameterBlobIndices);r.al();rd(r,v.m_CommonParameters);rd(r,v.m_SerializedKeywordStateMask);r.al();}
template<class F> void refs(S_SerializedProgram&,F&){}
struct S_SerializedPass {
    std::vector<S_pair3> m_NameIndices;
    i32 m_Type{};
    S_SerializedShaderState m_State;
    u32 m_ProgramMask{};
    S_SerializedProgram progVertex;
    S_SerializedProgram progFragment;
    S_SerializedProgram progGeometry;
    S_SerializedProgram progHull;
    S_SerializedProgram progDomain;
    S_SerializedProgram progRayTracing;
    u8 m_HasInstancingVariant{};
    u8 m_HasProceduralInstancingVariant{};
    std::string m_UseName;
    std::string m_Name;
    std::string m_TextureName;
    S_SerializedTagMap m_Tags;
};
inline void rd(Rd&r,S_SerializedPass&v){rd(r,v.m_NameIndices);rd(r,v.m_Type);rd(r,v.m_State);rd(r,v.m_ProgramMask);rd(r,v.progVertex);rd(r,v.progFragment);rd(r,v.progGeometry);rd(r,v.progHull);rd(r,v.progDomain);rd(r,v.progRayTracing);rd(r,v.m_HasInstancingVariant);rd(r,v.m_HasProceduralInstancingVariant);r.al();rd(r,v.m_UseName);r.al();rd(r,v.m_Name);r.al();rd(r,v.m_TextureName);r.al();rd(r,v.m_Tags);}
template<class F> void refs(S_SerializedPass&,F&){}
struct S_SerializedSubShader {
    std::vector<S_SerializedPass> m_Passes;
    S_SerializedTagMap m_Tags;
    i32 m_LOD{};
};
inline void rd(Rd&r,S_SerializedSubShader&v){rd(r,v.m_Passes);r.al();rd(r,v.m_Tags);rd(r,v.m_LOD);}
template<class F> void refs(S_SerializedSubShader&,F&){}
struct S_SerializedShaderDependency {
    std::string from;
    std::string to;
};
inline void rd(Rd&r,S_SerializedShaderDependency&v){rd(r,v.from);r.al();rd(r,v.to);r.al();}
template<class F> void refs(S_SerializedShaderDependency&,F&){}
struct S_SerializedCustomEditorForRenderPipeline {
    std::string customEditorName;
    std::string renderPipelineType;
};
inline void rd(Rd&r,S_SerializedCustomEditorForRenderPipeline&v){rd(r,v.customEditorName);r.al();rd(r,v.renderPipelineType);r.al();}
template<class F> void refs(S_SerializedCustomEditorForRenderPipeline&,F&){}
struct S_SerializedShader {
    S_SerializedProperties m_PropInfo;
    std::vector<S_SerializedSubShader> m_SubShaders;
    std::vector<std::string> m_KeywordNames;
    std::vector<u8> m_KeywordFlags;
    std::string m_Name;
    std::string m_CustomEditorName;
    std::string m_FallbackName;
    std::vector<S_SerializedShaderDependency> m_Dependencies;
    std::vector<S_SerializedCustomEditorForRenderPipeline> m_CustomEditorForRenderPipelines;
    u8 m_DisableNoSubshadersMessage{};
};
inline void rd(Rd&r,S_SerializedShader&v){rd(r,v.m_PropInfo);rd(r,v.m_SubShaders);r.al();rd(r,v.m_KeywordNames);r.al();rd(r,v.m_KeywordFlags);r.al();rd(r,v.m_Name);r.al();rd(r,v.m_CustomEditorName);r.al();rd(r,v.m_FallbackName);r.al();rd(r,v.m_Dependencies);r.al();rd(r,v.m_CustomEditorForRenderPipelines);r.al();rd(r,v.m_DisableNoSubshadersMessage);r.al();}
template<class F> void refs(S_SerializedShader&,F&){}
struct S_pair6 {
    std::string first;
    Obj* second{};
};
inline void rd(Rd&r,S_pair6&v){rd(r,v.first);r.al();rd(r,v.second);}
template<class F> void refs(S_pair6&v,F&f){refs(v.second,f);}
struct S_GUID {
    u32 data_0{};
    u32 data_1{};
    u32 data_2{};
    u32 data_3{};
};
inline void rd(Rd&r,S_GUID&v){rd(r,v.data_0);rd(r,v.data_1);rd(r,v.data_2);rd(r,v.data_3);}
template<class F> void refs(S_GUID&,F&){}
struct N_Shader {
    std::string m_Name;
    S_SerializedShader m_ParsedForm;
    std::vector<u32> platforms;
    std::vector<std::vector<u32>> offsets;
    std::vector<std::vector<u32>> compressedLengths;
    std::vector<std::vector<u32>> decompressedLengths;
    std::vector<u8> compressedBlob;
    std::vector<u32> stageCounts;
    std::vector<Obj*> m_Dependencies;
    std::vector<S_pair6> m_NonModifiableTextures;
    u8 m_ShaderIsBaked{};
    S_GUID m_AssetGUID;
    i64 m_AssetLocalIdentifierInFile{};
};
inline void rd(Rd&r,N_Shader&v){rd(r,v.m_Name);r.al();rd(r,v.m_ParsedForm);rd(r,v.platforms);r.al();rd(r,v.offsets);r.al();rd(r,v.compressedLengths);r.al();rd(r,v.decompressedLengths);r.al();rd(r,v.compressedBlob);r.al();rd(r,v.stageCounts);r.al();rd(r,v.m_Dependencies);r.al();rd(r,v.m_NonModifiableTextures);rd(r,v.m_ShaderIsBaked);r.al();rd(r,v.m_AssetGUID);rd(r,v.m_AssetLocalIdentifierInFile);}
template<class F> void refs(N_Shader&v,F&f){refs(v.m_Dependencies,f);refs(v.m_NonModifiableTextures,f);}
struct N_TextAsset {
    std::string m_Name;
    std::string m_Script;
};
inline void rd(Rd&r,N_TextAsset&v){rd(r,v.m_Name);r.al();rd(r,v.m_Script);r.al();}
template<class F> void refs(N_TextAsset&,F&){}
struct N_Rigidbody {
    Obj* m_GameObject{};
    float m_Mass{};
    float m_LinearDamping{};
    float m_AngularDamping{};
    V3 m_CenterOfMass{};
    V3 m_InertiaTensor{};
    Q4 m_InertiaRotation{};
    S_BitField m_IncludeLayers;
    S_BitField m_ExcludeLayers;
    u8 m_ImplicitCom{};
    u8 m_ImplicitTensor{};
    u8 m_UseGravity{};
    u8 m_IsKinematic{};
    u8 m_Interpolate{};
    i32 m_Constraints{};
    i32 m_CollisionDetection{};
};
inline void rd(Rd&r,N_Rigidbody&v){rd(r,v.m_GameObject);rd(r,v.m_Mass);rd(r,v.m_LinearDamping);rd(r,v.m_AngularDamping);rd(r,v.m_CenterOfMass);rd(r,v.m_InertiaTensor);rd(r,v.m_InertiaRotation);rd(r,v.m_IncludeLayers);rd(r,v.m_ExcludeLayers);rd(r,v.m_ImplicitCom);rd(r,v.m_ImplicitTensor);rd(r,v.m_UseGravity);rd(r,v.m_IsKinematic);rd(r,v.m_Interpolate);r.al();rd(r,v.m_Constraints);rd(r,v.m_CollisionDetection);}
template<class F> void refs(N_Rigidbody&v,F&f){refs(v.m_GameObject,f);}
struct N_MeshCollider {
    Obj* m_GameObject{};
    Obj* m_Material{};
    S_BitField m_IncludeLayers;
    S_BitField m_ExcludeLayers;
    i32 m_LayerOverridePriority{};
    u8 m_IsTrigger{};
    u8 m_ProvidesContacts{};
    u8 m_Enabled{};
    u8 m_Convex{};
    i32 m_CookingOptions{};
    Obj* m_Mesh{};
};
inline void rd(Rd&r,N_MeshCollider&v){rd(r,v.m_GameObject);rd(r,v.m_Material);rd(r,v.m_IncludeLayers);rd(r,v.m_ExcludeLayers);rd(r,v.m_LayerOverridePriority);rd(r,v.m_IsTrigger);rd(r,v.m_ProvidesContacts);r.al();rd(r,v.m_Enabled);r.al();rd(r,v.m_Convex);r.al();rd(r,v.m_CookingOptions);r.al();rd(r,v.m_Mesh);}
template<class F> void refs(N_MeshCollider&v,F&f){refs(v.m_GameObject,f);refs(v.m_Material,f);refs(v.m_Mesh,f);}
struct N_BoxCollider {
    Obj* m_GameObject{};
    Obj* m_Material{};
    S_BitField m_IncludeLayers;
    S_BitField m_ExcludeLayers;
    i32 m_LayerOverridePriority{};
    u8 m_IsTrigger{};
    u8 m_ProvidesContacts{};
    u8 m_Enabled{};
    V3 m_Size{};
    V3 m_Center{};
};
inline void rd(Rd&r,N_BoxCollider&v){rd(r,v.m_GameObject);rd(r,v.m_Material);rd(r,v.m_IncludeLayers);rd(r,v.m_ExcludeLayers);rd(r,v.m_LayerOverridePriority);rd(r,v.m_IsTrigger);rd(r,v.m_ProvidesContacts);r.al();rd(r,v.m_Enabled);r.al();rd(r,v.m_Size);rd(r,v.m_Center);}
template<class F> void refs(N_BoxCollider&v,F&f){refs(v.m_GameObject,f);refs(v.m_Material,f);}
struct S_Keyframe {
    float time{};
    Q4 value{};
    Q4 inSlope{};
    Q4 outSlope{};
    i32 weightedMode{};
    Q4 inWeight{};
    Q4 outWeight{};
};
inline void rd(Rd&r,S_Keyframe&v){rd(r,v.time);rd(r,v.value);rd(r,v.inSlope);rd(r,v.outSlope);rd(r,v.weightedMode);rd(r,v.inWeight);rd(r,v.outWeight);}
template<class F> void refs(S_Keyframe&,F&){}
struct S_AnimationCurve {
    std::vector<S_Keyframe> m_Curve;
    i32 m_PreInfinity{};
    i32 m_PostInfinity{};
    i32 m_RotationOrder{};
};
inline void rd(Rd&r,S_AnimationCurve&v){rd(r,v.m_Curve);r.al();rd(r,v.m_PreInfinity);rd(r,v.m_PostInfinity);rd(r,v.m_RotationOrder);}
template<class F> void refs(S_AnimationCurve&,F&){}
struct S_QuaternionCurve {
    S_AnimationCurve curve;
    std::string path;
};
inline void rd(Rd&r,S_QuaternionCurve&v){rd(r,v.curve);rd(r,v.path);r.al();}
template<class F> void refs(S_QuaternionCurve&,F&){}
struct S_PackedBitVector3 {
    u32 m_NumItems{};
    std::vector<u8> m_Data;
};
inline void rd(Rd&r,S_PackedBitVector3&v){rd(r,v.m_NumItems);rd(r,v.m_Data);r.al();}
template<class F> void refs(S_PackedBitVector3&,F&){}
struct S_CompressedAnimationCurve {
    std::string m_Path;
    S_PackedBitVector2 m_Times;
    S_PackedBitVector3 m_Values;
    S_PackedBitVector m_Slopes;
    i32 m_PreInfinity{};
    i32 m_PostInfinity{};
};
inline void rd(Rd&r,S_CompressedAnimationCurve&v){rd(r,v.m_Path);r.al();rd(r,v.m_Times);rd(r,v.m_Values);rd(r,v.m_Slopes);rd(r,v.m_PreInfinity);rd(r,v.m_PostInfinity);}
template<class F> void refs(S_CompressedAnimationCurve&,F&){}
struct S_Keyframe2 {
    float time{};
    V3 value{};
    V3 inSlope{};
    V3 outSlope{};
    i32 weightedMode{};
    V3 inWeight{};
    V3 outWeight{};
};
inline void rd(Rd&r,S_Keyframe2&v){rd(r,v.time);rd(r,v.value);rd(r,v.inSlope);rd(r,v.outSlope);rd(r,v.weightedMode);rd(r,v.inWeight);rd(r,v.outWeight);}
template<class F> void refs(S_Keyframe2&,F&){}
struct S_AnimationCurve2 {
    std::vector<S_Keyframe2> m_Curve;
    i32 m_PreInfinity{};
    i32 m_PostInfinity{};
    i32 m_RotationOrder{};
};
inline void rd(Rd&r,S_AnimationCurve2&v){rd(r,v.m_Curve);r.al();rd(r,v.m_PreInfinity);rd(r,v.m_PostInfinity);rd(r,v.m_RotationOrder);}
template<class F> void refs(S_AnimationCurve2&,F&){}
struct S_Vector3Curve {
    S_AnimationCurve2 curve;
    std::string path;
};
inline void rd(Rd&r,S_Vector3Curve&v){rd(r,v.curve);rd(r,v.path);r.al();}
template<class F> void refs(S_Vector3Curve&,F&){}
struct S_Keyframe3 {
    float time{};
    float value{};
    float inSlope{};
    float outSlope{};
    i32 weightedMode{};
    float inWeight{};
    float outWeight{};
};
inline void rd(Rd&r,S_Keyframe3&v){rd(r,v.time);rd(r,v.value);rd(r,v.inSlope);rd(r,v.outSlope);rd(r,v.weightedMode);rd(r,v.inWeight);rd(r,v.outWeight);}
template<class F> void refs(S_Keyframe3&,F&){}
struct S_AnimationCurve3 {
    std::vector<S_Keyframe3> m_Curve;
    i32 m_PreInfinity{};
    i32 m_PostInfinity{};
    i32 m_RotationOrder{};
};
inline void rd(Rd&r,S_AnimationCurve3&v){rd(r,v.m_Curve);r.al();rd(r,v.m_PreInfinity);rd(r,v.m_PostInfinity);rd(r,v.m_RotationOrder);}
template<class F> void refs(S_AnimationCurve3&,F&){}
struct S_FloatCurve {
    S_AnimationCurve3 curve;
    std::string attribute;
    std::string path;
    i32 classID{};
    Obj* script{};
    i32 flags{};
};
inline void rd(Rd&r,S_FloatCurve&v){rd(r,v.curve);rd(r,v.attribute);r.al();rd(r,v.path);r.al();rd(r,v.classID);rd(r,v.script);rd(r,v.flags);}
template<class F> void refs(S_FloatCurve&v,F&f){refs(v.script,f);}
struct S_PPtrKeyframe {
    float time{};
    Obj* value{};
};
inline void rd(Rd&r,S_PPtrKeyframe&v){rd(r,v.time);rd(r,v.value);}
template<class F> void refs(S_PPtrKeyframe&v,F&f){refs(v.value,f);}
struct S_PPtrCurve {
    std::vector<S_PPtrKeyframe> curve;
    std::string attribute;
    std::string path;
    i32 classID{};
    Obj* script{};
    i32 flags{};
};
inline void rd(Rd&r,S_PPtrCurve&v){rd(r,v.curve);r.al();rd(r,v.attribute);r.al();rd(r,v.path);r.al();rd(r,v.classID);rd(r,v.script);rd(r,v.flags);}
template<class F> void refs(S_PPtrCurve&v,F&f){refs(v.curve,f);refs(v.script,f);}
struct S_float3 {
    float x{};
    float y{};
    float z{};
};
inline void rd(Rd&r,S_float3&v){rd(r,v.x);rd(r,v.y);rd(r,v.z);}
template<class F> void refs(S_float3&,F&){}
struct S_float4 {
    float x{};
    float y{};
    float z{};
    float w{};
};
inline void rd(Rd&r,S_float4&v){rd(r,v.x);rd(r,v.y);rd(r,v.z);rd(r,v.w);}
template<class F> void refs(S_float4&,F&){}
struct S_xform {
    S_float3 t;
    S_float4 q;
    S_float3 s;
};
inline void rd(Rd&r,S_xform&v){rd(r,v.t);rd(r,v.q);rd(r,v.s);}
template<class F> void refs(S_xform&,F&){}
struct S_HumanGoal {
    S_xform m_X;
    float m_WeightT{};
    float m_WeightR{};
    S_float3 m_HintT;
    float m_HintWeightT{};
};
inline void rd(Rd&r,S_HumanGoal&v){rd(r,v.m_X);rd(r,v.m_WeightT);rd(r,v.m_WeightR);rd(r,v.m_HintT);rd(r,v.m_HintWeightT);}
template<class F> void refs(S_HumanGoal&,F&){}
struct S_HandPose {
    S_xform m_GrabX;
    std::vector<float> m_DoFArray;
    float m_Override{};
    float m_CloseOpen{};
    float m_InOut{};
    float m_Grab{};
};
inline void rd(Rd&r,S_HandPose&v){rd(r,v.m_GrabX);rd(r,v.m_DoFArray);rd(r,v.m_Override);rd(r,v.m_CloseOpen);rd(r,v.m_InOut);rd(r,v.m_Grab);}
template<class F> void refs(S_HandPose&,F&){}
struct S_HumanPose {
    S_xform m_RootX;
    S_float3 m_LookAtPosition;
    S_float4 m_LookAtWeight;
    std::vector<S_HumanGoal> m_GoalArray;
    S_HandPose m_LeftHandPose;
    S_HandPose m_RightHandPose;
    std::vector<float> m_DoFArray;
    std::vector<S_float3> m_TDoFArray;
};
inline void rd(Rd&r,S_HumanPose&v){rd(r,v.m_RootX);rd(r,v.m_LookAtPosition);rd(r,v.m_LookAtWeight);rd(r,v.m_GoalArray);rd(r,v.m_LeftHandPose);rd(r,v.m_RightHandPose);rd(r,v.m_DoFArray);rd(r,v.m_TDoFArray);}
template<class F> void refs(S_HumanPose&,F&){}
struct S_StreamedClip {
    std::vector<u32> data;
    u16 curveCount{};
    u16 discreteCurveCount{};
};
inline void rd(Rd&r,S_StreamedClip&v){rd(r,v.data);rd(r,v.curveCount);rd(r,v.discreteCurveCount);}
template<class F> void refs(S_StreamedClip&,F&){}
struct S_DenseClip {
    i32 m_FrameCount{};
    u32 m_CurveCount{};
    float m_SampleRate{};
    float m_BeginTime{};
    std::vector<float> m_SampleArray;
};
inline void rd(Rd&r,S_DenseClip&v){rd(r,v.m_FrameCount);rd(r,v.m_CurveCount);rd(r,v.m_SampleRate);rd(r,v.m_BeginTime);rd(r,v.m_SampleArray);}
template<class F> void refs(S_DenseClip&,F&){}
struct S_ConstantClip {
    std::vector<float> data;
};
inline void rd(Rd&r,S_ConstantClip&v){rd(r,v.data);}
template<class F> void refs(S_ConstantClip&,F&){}
struct S_Clip {
    S_StreamedClip m_StreamedClip;
    S_DenseClip m_DenseClip;
    S_ConstantClip m_ConstantClip;
};
inline void rd(Rd&r,S_Clip&v){rd(r,v.m_StreamedClip);rd(r,v.m_DenseClip);rd(r,v.m_ConstantClip);}
template<class F> void refs(S_Clip&,F&){}
struct S_OffsetPtr {
    S_Clip data;
};
inline void rd(Rd&r,S_OffsetPtr&v){rd(r,v.data);}
template<class F> void refs(S_OffsetPtr&,F&){}
struct S_ValueDelta {
    float m_Start{};
    float m_Stop{};
};
inline void rd(Rd&r,S_ValueDelta&v){rd(r,v.m_Start);rd(r,v.m_Stop);}
template<class F> void refs(S_ValueDelta&,F&){}
struct S_ClipMuscleConstant {
    S_HumanPose m_DeltaPose;
    S_xform m_StartX;
    S_xform m_StopX;
    S_xform m_LeftFootStartX;
    S_xform m_RightFootStartX;
    S_float3 m_AverageSpeed;
    S_OffsetPtr m_Clip;
    float m_StartTime{};
    float m_StopTime{};
    float m_OrientationOffsetY{};
    float m_Level{};
    float m_CycleOffset{};
    float m_AverageAngularSpeed{};
    std::vector<i32> m_IndexArray;
    std::vector<S_ValueDelta> m_ValueArrayDelta;
    std::vector<float> m_ValueArrayReferencePose;
    u8 m_Mirror{};
    u8 m_LoopTime{};
    u8 m_LoopBlend{};
    u8 m_LoopBlendOrientation{};
    u8 m_LoopBlendPositionY{};
    u8 m_LoopBlendPositionXZ{};
    u8 m_StartAtOrigin{};
    u8 m_KeepOriginalOrientation{};
    u8 m_KeepOriginalPositionY{};
    u8 m_KeepOriginalPositionXZ{};
    u8 m_HeightFromFeet{};
};
inline void rd(Rd&r,S_ClipMuscleConstant&v){rd(r,v.m_DeltaPose);rd(r,v.m_StartX);rd(r,v.m_StopX);rd(r,v.m_LeftFootStartX);rd(r,v.m_RightFootStartX);rd(r,v.m_AverageSpeed);rd(r,v.m_Clip);rd(r,v.m_StartTime);rd(r,v.m_StopTime);rd(r,v.m_OrientationOffsetY);rd(r,v.m_Level);rd(r,v.m_CycleOffset);rd(r,v.m_AverageAngularSpeed);rd(r,v.m_IndexArray);rd(r,v.m_ValueArrayDelta);rd(r,v.m_ValueArrayReferencePose);rd(r,v.m_Mirror);rd(r,v.m_LoopTime);rd(r,v.m_LoopBlend);rd(r,v.m_LoopBlendOrientation);rd(r,v.m_LoopBlendPositionY);rd(r,v.m_LoopBlendPositionXZ);rd(r,v.m_StartAtOrigin);rd(r,v.m_KeepOriginalOrientation);rd(r,v.m_KeepOriginalPositionY);rd(r,v.m_KeepOriginalPositionXZ);rd(r,v.m_HeightFromFeet);r.al();}
template<class F> void refs(S_ClipMuscleConstant&,F&){}
struct S_GenericBinding {
    u32 path{};
    u32 attribute{};
    Obj* script{};
    i32 typeID{};
    u8 customType{};
    u8 isPPtrCurve{};
    u8 isIntCurve{};
    u8 isSerializeReferenceCurve{};
};
inline void rd(Rd&r,S_GenericBinding&v){rd(r,v.path);rd(r,v.attribute);rd(r,v.script);rd(r,v.typeID);rd(r,v.customType);rd(r,v.isPPtrCurve);rd(r,v.isIntCurve);rd(r,v.isSerializeReferenceCurve);r.al();}
template<class F> void refs(S_GenericBinding&v,F&f){refs(v.script,f);}
struct S_AnimationClipBindingConstant {
    std::vector<S_GenericBinding> genericBindings;
    std::vector<Obj*> pptrCurveMapping;
};
inline void rd(Rd&r,S_AnimationClipBindingConstant&v){rd(r,v.genericBindings);r.al();rd(r,v.pptrCurveMapping);r.al();}
template<class F> void refs(S_AnimationClipBindingConstant&v,F&f){refs(v.genericBindings,f);refs(v.pptrCurveMapping,f);}
struct S_AnimationEvent {
    float time{};
    std::string functionName;
    std::string data;
    Obj* objectReferenceParameter{};
    float floatParameter{};
    i32 intParameter{};
    i32 messageOptions{};
};
inline void rd(Rd&r,S_AnimationEvent&v){rd(r,v.time);rd(r,v.functionName);r.al();rd(r,v.data);r.al();rd(r,v.objectReferenceParameter);rd(r,v.floatParameter);rd(r,v.intParameter);rd(r,v.messageOptions);}
template<class F> void refs(S_AnimationEvent&v,F&f){refs(v.objectReferenceParameter,f);}
struct N_AnimationClip {
    std::string m_Name;
    u8 m_Legacy{};
    u8 m_Compressed{};
    u8 m_UseHighQualityCurve{};
    std::vector<S_QuaternionCurve> m_RotationCurves;
    std::vector<S_CompressedAnimationCurve> m_CompressedRotationCurves;
    std::vector<S_Vector3Curve> m_EulerCurves;
    std::vector<S_Vector3Curve> m_PositionCurves;
    std::vector<S_Vector3Curve> m_ScaleCurves;
    std::vector<S_FloatCurve> m_FloatCurves;
    std::vector<S_PPtrCurve> m_PPtrCurves;
    float m_SampleRate{};
    i32 m_WrapMode{};
    S_AABB m_Bounds;
    u32 m_MuscleClipSize{};
    S_ClipMuscleConstant m_MuscleClip;
    S_AnimationClipBindingConstant m_ClipBindingConstant;
    u8 m_HasGenericRootTransform{};
    u8 m_HasMotionFloatCurves{};
    std::vector<S_AnimationEvent> m_Events;
};
inline void rd(Rd&r,N_AnimationClip&v){rd(r,v.m_Name);r.al();rd(r,v.m_Legacy);rd(r,v.m_Compressed);rd(r,v.m_UseHighQualityCurve);r.al();rd(r,v.m_RotationCurves);r.al();rd(r,v.m_CompressedRotationCurves);r.al();rd(r,v.m_EulerCurves);r.al();rd(r,v.m_PositionCurves);r.al();rd(r,v.m_ScaleCurves);r.al();rd(r,v.m_FloatCurves);r.al();rd(r,v.m_PPtrCurves);r.al();rd(r,v.m_SampleRate);rd(r,v.m_WrapMode);rd(r,v.m_Bounds);rd(r,v.m_MuscleClipSize);rd(r,v.m_MuscleClip);rd(r,v.m_ClipBindingConstant);rd(r,v.m_HasGenericRootTransform);rd(r,v.m_HasMotionFloatCurves);r.al();rd(r,v.m_Events);r.al();}
template<class F> void refs(N_AnimationClip&v,F&f){refs(v.m_FloatCurves,f);refs(v.m_PPtrCurves,f);refs(v.m_ClipBindingConstant,f);refs(v.m_Events,f);}
struct N_AudioListener {
    Obj* m_GameObject{};
    u8 m_Enabled{};
};
inline void rd(Rd&r,N_AudioListener&v){rd(r,v.m_GameObject);rd(r,v.m_Enabled);r.al();}
template<class F> void refs(N_AudioListener&v,F&f){refs(v.m_GameObject,f);}
struct N_AudioSource {
    Obj* m_GameObject{};
    u8 m_Enabled{};
    Obj* OutputAudioMixerGroup{};
    Obj* m_audioClip{};
    Obj* m_Resource{};
    u8 m_PlayOnAwake{};
    float m_Volume{};
    float m_Pitch{};
    u8 Loop{};
    u8 Mute{};
    u8 Spatialize{};
    u8 SpatializePostEffects{};
    i32 Priority{};
    float DopplerLevel{};
    float MinDistance{};
    float MaxDistance{};
    float Pan2D{};
    i32 rolloffMode{};
    u8 BypassEffects{};
    u8 BypassListenerEffects{};
    u8 BypassReverbZones{};
    S_AnimationCurve3 rolloffCustomCurve;
    S_AnimationCurve3 panLevelCustomCurve;
    S_AnimationCurve3 spreadCustomCurve;
    S_AnimationCurve3 reverbZoneMixCustomCurve;
};
inline void rd(Rd&r,N_AudioSource&v){rd(r,v.m_GameObject);rd(r,v.m_Enabled);r.al();rd(r,v.OutputAudioMixerGroup);rd(r,v.m_audioClip);rd(r,v.m_Resource);rd(r,v.m_PlayOnAwake);r.al();rd(r,v.m_Volume);rd(r,v.m_Pitch);rd(r,v.Loop);rd(r,v.Mute);rd(r,v.Spatialize);rd(r,v.SpatializePostEffects);r.al();rd(r,v.Priority);rd(r,v.DopplerLevel);rd(r,v.MinDistance);rd(r,v.MaxDistance);rd(r,v.Pan2D);rd(r,v.rolloffMode);rd(r,v.BypassEffects);rd(r,v.BypassListenerEffects);rd(r,v.BypassReverbZones);r.al();rd(r,v.rolloffCustomCurve);rd(r,v.panLevelCustomCurve);rd(r,v.spreadCustomCurve);rd(r,v.reverbZoneMixCustomCurve);}
template<class F> void refs(N_AudioSource&v,F&f){refs(v.m_GameObject,f);refs(v.OutputAudioMixerGroup,f);refs(v.m_audioClip,f);refs(v.m_Resource,f);}
struct S_StreamedResource {
    std::string m_Source;
    u64 m_Offset{};
    u64 m_Size{};
};
inline void rd(Rd&r,S_StreamedResource&v){rd(r,v.m_Source);r.al();rd(r,v.m_Offset);rd(r,v.m_Size);}
template<class F> void refs(S_StreamedResource&,F&){}
struct N_AudioClip {
    std::string m_Name;
    i32 m_LoadType{};
    i32 m_Channels{};
    i32 m_Frequency{};
    i32 m_BitsPerSample{};
    float m_Length{};
    u8 m_IsTrackerFormat{};
    u8 m_Ambisonic{};
    i32 m_SubsoundIndex{};
    u8 m_PreloadAudioData{};
    u8 m_LoadInBackground{};
    u8 m_Legacy3D{};
    S_StreamedResource m_Resource;
    i32 m_CompressionFormat{};
};
inline void rd(Rd&r,N_AudioClip&v){rd(r,v.m_Name);r.al();rd(r,v.m_LoadType);rd(r,v.m_Channels);rd(r,v.m_Frequency);rd(r,v.m_BitsPerSample);rd(r,v.m_Length);rd(r,v.m_IsTrackerFormat);rd(r,v.m_Ambisonic);r.al();rd(r,v.m_SubsoundIndex);rd(r,v.m_PreloadAudioData);rd(r,v.m_LoadInBackground);rd(r,v.m_Legacy3D);r.al();rd(r,v.m_Resource);rd(r,v.m_CompressionFormat);r.al();}
template<class F> void refs(N_AudioClip&,F&){}
struct N_RenderTexture {
    std::string m_Name;
    u8 m_IsAlphaChannelOptional{};
    i32 m_Width{};
    i32 m_Height{};
    i32 m_AntiAliasing{};
    i32 m_MipCount{};
    i32 m_DepthStencilFormat{};
    i32 m_ColorFormat{};
    u8 m_MipMap{};
    u8 m_GenerateMips{};
    u8 m_SRGB{};
    u8 m_UseDynamicScale{};
    u8 m_UseDynamicScaleExplicit{};
    u8 m_BindMS{};
    u8 m_EnableCompatibleFormat{};
    u8 m_EnableRandomWrite{};
    S_GLTextureSettings m_TextureSettings;
    i32 m_Dimension{};
    i32 m_VolumeDepth{};
    i32 m_ShadowSamplingMode{};
};
inline void rd(Rd&r,N_RenderTexture&v){rd(r,v.m_Name);r.al();rd(r,v.m_IsAlphaChannelOptional);r.al();rd(r,v.m_Width);rd(r,v.m_Height);rd(r,v.m_AntiAliasing);rd(r,v.m_MipCount);rd(r,v.m_DepthStencilFormat);rd(r,v.m_ColorFormat);rd(r,v.m_MipMap);rd(r,v.m_GenerateMips);rd(r,v.m_SRGB);rd(r,v.m_UseDynamicScale);rd(r,v.m_UseDynamicScaleExplicit);rd(r,v.m_BindMS);rd(r,v.m_EnableCompatibleFormat);rd(r,v.m_EnableRandomWrite);r.al();rd(r,v.m_TextureSettings);rd(r,v.m_Dimension);rd(r,v.m_VolumeDepth);rd(r,v.m_ShadowSamplingMode);}
template<class F> void refs(N_RenderTexture&,F&){}
struct S_HumanPoseMask {
    u32 word0{};
    u32 word1{};
    u32 word2{};
};
inline void rd(Rd&r,S_HumanPoseMask&v){rd(r,v.word0);rd(r,v.word1);rd(r,v.word2);}
template<class F> void refs(S_HumanPoseMask&,F&){}
struct S_SkeletonMaskElement {
    u32 m_PathHash{};
    float m_Weight{};
};
inline void rd(Rd&r,S_SkeletonMaskElement&v){rd(r,v.m_PathHash);rd(r,v.m_Weight);}
template<class F> void refs(S_SkeletonMaskElement&,F&){}
struct S_SkeletonMask {
    std::vector<S_SkeletonMaskElement> m_Data;
};
inline void rd(Rd&r,S_SkeletonMask&v){rd(r,v.m_Data);}
template<class F> void refs(S_SkeletonMask&,F&){}
struct S_OffsetPtr3 {
    S_SkeletonMask data;
};
inline void rd(Rd&r,S_OffsetPtr3&v){rd(r,v.data);}
template<class F> void refs(S_OffsetPtr3&,F&){}
struct S_LayerConstant {
    u32 m_StateMachineIndex{};
    u32 m_StateMachineSynchronizedLayerIndex{};
    S_HumanPoseMask m_BodyMask;
    S_OffsetPtr3 m_SkeletonMask;
    u32 m_Binding{};
    i32 int_m_LayerBlendingMode{};
    float m_DefaultWeight{};
    u8 m_IKPass{};
    u8 m_SyncedLayerAffectsTiming{};
};
inline void rd(Rd&r,S_LayerConstant&v){rd(r,v.m_StateMachineIndex);rd(r,v.m_StateMachineSynchronizedLayerIndex);rd(r,v.m_BodyMask);rd(r,v.m_SkeletonMask);rd(r,v.m_Binding);rd(r,v.int_m_LayerBlendingMode);rd(r,v.m_DefaultWeight);rd(r,v.m_IKPass);rd(r,v.m_SyncedLayerAffectsTiming);r.al();}
template<class F> void refs(S_LayerConstant&,F&){}
struct S_OffsetPtr2 {
    S_LayerConstant data;
};
inline void rd(Rd&r,S_OffsetPtr2&v){rd(r,v.data);}
template<class F> void refs(S_OffsetPtr2&,F&){}
struct S_ConditionConstant {
    u32 m_ConditionMode{};
    u32 m_EventID{};
    float m_EventThreshold{};
    float m_ExitTime{};
};
inline void rd(Rd&r,S_ConditionConstant&v){rd(r,v.m_ConditionMode);rd(r,v.m_EventID);rd(r,v.m_EventThreshold);rd(r,v.m_ExitTime);}
template<class F> void refs(S_ConditionConstant&,F&){}
struct S_OffsetPtr7 {
    S_ConditionConstant data;
};
inline void rd(Rd&r,S_OffsetPtr7&v){rd(r,v.data);}
template<class F> void refs(S_OffsetPtr7&,F&){}
struct S_TransitionConstant {
    std::vector<S_OffsetPtr7> m_ConditionConstantArray;
    u32 m_DestinationState{};
    u32 m_FullPathID{};
    u32 m_ID{};
    u32 m_UserID{};
    float m_TransitionDuration{};
    float m_TransitionOffset{};
    float m_ExitTime{};
    u8 m_HasExitTime{};
    u8 m_HasFixedDuration{};
    i32 m_InterruptionSource{};
    u8 m_OrderedInterruption{};
    u8 m_CanTransitionToSelf{};
};
inline void rd(Rd&r,S_TransitionConstant&v){rd(r,v.m_ConditionConstantArray);rd(r,v.m_DestinationState);rd(r,v.m_FullPathID);rd(r,v.m_ID);rd(r,v.m_UserID);rd(r,v.m_TransitionDuration);rd(r,v.m_TransitionOffset);rd(r,v.m_ExitTime);rd(r,v.m_HasExitTime);rd(r,v.m_HasFixedDuration);r.al();rd(r,v.m_InterruptionSource);rd(r,v.m_OrderedInterruption);rd(r,v.m_CanTransitionToSelf);r.al();}
template<class F> void refs(S_TransitionConstant&,F&){}
struct S_OffsetPtr6 {
    S_TransitionConstant data;
};
inline void rd(Rd&r,S_OffsetPtr6&v){rd(r,v.data);}
template<class F> void refs(S_OffsetPtr6&,F&){}
struct S_Blend1dDataConstant {
    std::vector<float> m_ChildThresholdArray;
};
inline void rd(Rd&r,S_Blend1dDataConstant&v){rd(r,v.m_ChildThresholdArray);}
template<class F> void refs(S_Blend1dDataConstant&,F&){}
struct S_OffsetPtr10 {
    S_Blend1dDataConstant data;
};
inline void rd(Rd&r,S_OffsetPtr10&v){rd(r,v.data);}
template<class F> void refs(S_OffsetPtr10&,F&){}
struct S_MotionNeighborList {
    std::vector<u32> m_NeighborArray;
};
inline void rd(Rd&r,S_MotionNeighborList&v){rd(r,v.m_NeighborArray);}
template<class F> void refs(S_MotionNeighborList&,F&){}
struct S_Blend2dDataConstant {
    std::vector<V2> m_ChildPositionArray;
    std::vector<float> m_ChildMagnitudeArray;
    std::vector<V2> m_ChildPairVectorArray;
    std::vector<float> m_ChildPairAvgMagInvArray;
    std::vector<S_MotionNeighborList> m_ChildNeighborListArray;
};
inline void rd(Rd&r,S_Blend2dDataConstant&v){rd(r,v.m_ChildPositionArray);rd(r,v.m_ChildMagnitudeArray);rd(r,v.m_ChildPairVectorArray);rd(r,v.m_ChildPairAvgMagInvArray);rd(r,v.m_ChildNeighborListArray);}
template<class F> void refs(S_Blend2dDataConstant&,F&){}
struct S_OffsetPtr11 {
    S_Blend2dDataConstant data;
};
inline void rd(Rd&r,S_OffsetPtr11&v){rd(r,v.data);}
template<class F> void refs(S_OffsetPtr11&,F&){}
struct S_BlendDirectDataConstant {
    std::vector<u32> m_ChildBlendEventIDArray;
    u8 m_NormalizedBlendValues{};
};
inline void rd(Rd&r,S_BlendDirectDataConstant&v){rd(r,v.m_ChildBlendEventIDArray);rd(r,v.m_NormalizedBlendValues);r.al();}
template<class F> void refs(S_BlendDirectDataConstant&,F&){}
struct S_OffsetPtr12 {
    S_BlendDirectDataConstant data;
};
inline void rd(Rd&r,S_OffsetPtr12&v){rd(r,v.data);}
template<class F> void refs(S_OffsetPtr12&,F&){}
struct S_BlendTreeNodeConstant {
    u32 m_BlendType{};
    u32 m_BlendEventID{};
    u32 m_BlendEventYID{};
    std::vector<u32> m_ChildIndices;
    S_OffsetPtr10 m_Blend1dData;
    S_OffsetPtr11 m_Blend2dData;
    S_OffsetPtr12 m_BlendDirectData;
    u32 m_ClipID{};
    float m_Duration{};
    float m_CycleOffset{};
    u8 m_Mirror{};
};
inline void rd(Rd&r,S_BlendTreeNodeConstant&v){rd(r,v.m_BlendType);rd(r,v.m_BlendEventID);rd(r,v.m_BlendEventYID);rd(r,v.m_ChildIndices);rd(r,v.m_Blend1dData);rd(r,v.m_Blend2dData);rd(r,v.m_BlendDirectData);rd(r,v.m_ClipID);rd(r,v.m_Duration);rd(r,v.m_CycleOffset);rd(r,v.m_Mirror);r.al();}
template<class F> void refs(S_BlendTreeNodeConstant&,F&){}
struct S_OffsetPtr9 {
    S_BlendTreeNodeConstant data;
};
inline void rd(Rd&r,S_OffsetPtr9&v){rd(r,v.data);}
template<class F> void refs(S_OffsetPtr9&,F&){}
struct S_BlendTreeConstant {
    std::vector<S_OffsetPtr9> m_NodeArray;
};
inline void rd(Rd&r,S_BlendTreeConstant&v){rd(r,v.m_NodeArray);}
template<class F> void refs(S_BlendTreeConstant&,F&){}
struct S_OffsetPtr8 {
    S_BlendTreeConstant data;
};
inline void rd(Rd&r,S_OffsetPtr8&v){rd(r,v.data);}
template<class F> void refs(S_OffsetPtr8&,F&){}
struct S_StateConstant {
    std::vector<S_OffsetPtr6> m_TransitionConstantArray;
    std::vector<i32> m_BlendTreeConstantIndexArray;
    std::vector<S_OffsetPtr8> m_BlendTreeConstantArray;
    u32 m_NameID{};
    u32 m_PathID{};
    u32 m_FullPathID{};
    u32 m_TagID{};
    u32 m_SpeedParamID{};
    u32 m_MirrorParamID{};
    u32 m_CycleOffsetParamID{};
    u32 m_TimeParamID{};
    float m_Speed{};
    float m_CycleOffset{};
    u8 m_IKOnFeet{};
    u8 m_WriteDefaultValues{};
    u8 m_Loop{};
    u8 m_Mirror{};
};
inline void rd(Rd&r,S_StateConstant&v){rd(r,v.m_TransitionConstantArray);rd(r,v.m_BlendTreeConstantIndexArray);rd(r,v.m_BlendTreeConstantArray);rd(r,v.m_NameID);rd(r,v.m_PathID);rd(r,v.m_FullPathID);rd(r,v.m_TagID);rd(r,v.m_SpeedParamID);rd(r,v.m_MirrorParamID);rd(r,v.m_CycleOffsetParamID);rd(r,v.m_TimeParamID);rd(r,v.m_Speed);rd(r,v.m_CycleOffset);rd(r,v.m_IKOnFeet);rd(r,v.m_WriteDefaultValues);rd(r,v.m_Loop);rd(r,v.m_Mirror);r.al();}
template<class F> void refs(S_StateConstant&,F&){}
struct S_OffsetPtr5 {
    S_StateConstant data;
};
inline void rd(Rd&r,S_OffsetPtr5&v){rd(r,v.data);}
template<class F> void refs(S_OffsetPtr5&,F&){}
struct S_SelectorTransitionConstant {
    u32 m_Destination{};
    std::vector<S_OffsetPtr7> m_ConditionConstantArray;
};
inline void rd(Rd&r,S_SelectorTransitionConstant&v){rd(r,v.m_Destination);rd(r,v.m_ConditionConstantArray);}
template<class F> void refs(S_SelectorTransitionConstant&,F&){}
struct S_OffsetPtr14 {
    S_SelectorTransitionConstant data;
};
inline void rd(Rd&r,S_OffsetPtr14&v){rd(r,v.data);}
template<class F> void refs(S_OffsetPtr14&,F&){}
struct S_SelectorStateConstant {
    std::vector<S_OffsetPtr14> m_TransitionConstantArray;
    u32 m_FullPathID{};
    u8 m_IsEntry{};
};
inline void rd(Rd&r,S_SelectorStateConstant&v){rd(r,v.m_TransitionConstantArray);rd(r,v.m_FullPathID);rd(r,v.m_IsEntry);r.al();}
template<class F> void refs(S_SelectorStateConstant&,F&){}
struct S_OffsetPtr13 {
    S_SelectorStateConstant data;
};
inline void rd(Rd&r,S_OffsetPtr13&v){rd(r,v.data);}
template<class F> void refs(S_OffsetPtr13&,F&){}
struct S_StateMachineConstant {
    std::vector<S_OffsetPtr5> m_StateConstantArray;
    std::vector<S_OffsetPtr6> m_AnyStateTransitionConstantArray;
    std::vector<S_OffsetPtr13> m_SelectorStateConstantArray;
    u32 m_DefaultState{};
    u32 m_SynchronizedLayerCount{};
};
inline void rd(Rd&r,S_StateMachineConstant&v){rd(r,v.m_StateConstantArray);rd(r,v.m_AnyStateTransitionConstantArray);rd(r,v.m_SelectorStateConstantArray);rd(r,v.m_DefaultState);rd(r,v.m_SynchronizedLayerCount);}
template<class F> void refs(S_StateMachineConstant&,F&){}
struct S_OffsetPtr4 {
    S_StateMachineConstant data;
};
inline void rd(Rd&r,S_OffsetPtr4&v){rd(r,v.data);}
template<class F> void refs(S_OffsetPtr4&,F&){}
struct S_ValueConstant {
    u32 m_ID{};
    u32 m_Type{};
    u32 m_Index{};
};
inline void rd(Rd&r,S_ValueConstant&v){rd(r,v.m_ID);rd(r,v.m_Type);rd(r,v.m_Index);}
template<class F> void refs(S_ValueConstant&,F&){}
struct S_ValueArrayConstant {
    std::vector<S_ValueConstant> m_ValueArray;
};
inline void rd(Rd&r,S_ValueArrayConstant&v){rd(r,v.m_ValueArray);}
template<class F> void refs(S_ValueArrayConstant&,F&){}
struct S_OffsetPtr15 {
    S_ValueArrayConstant data;
};
inline void rd(Rd&r,S_OffsetPtr15&v){rd(r,v.data);}
template<class F> void refs(S_OffsetPtr15&,F&){}
struct S_EntityId {
};
inline void rd(Rd&r,S_EntityId&v){}
template<class F> void refs(S_EntityId&,F&){}
struct S_ValueArray {
    std::vector<S_float3> m_PositionValues;
    std::vector<S_float4> m_QuaternionValues;
    std::vector<S_float3> m_ScaleValues;
    std::vector<float> m_FloatValues;
    std::vector<i32> m_IntValues;
    std::vector<u8> m_BoolValues;
    std::vector<S_EntityId> m_EntityIdValues;
};
inline void rd(Rd&r,S_ValueArray&v){rd(r,v.m_PositionValues);rd(r,v.m_QuaternionValues);rd(r,v.m_ScaleValues);rd(r,v.m_FloatValues);rd(r,v.m_IntValues);rd(r,v.m_BoolValues);r.al();rd(r,v.m_EntityIdValues);}
template<class F> void refs(S_ValueArray&,F&){}
struct S_OffsetPtr16 {
    S_ValueArray data;
};
inline void rd(Rd&r,S_OffsetPtr16&v){rd(r,v.data);}
template<class F> void refs(S_OffsetPtr16&,F&){}
struct S_ControllerConstant {
    std::vector<S_OffsetPtr2> m_LayerArray;
    std::vector<S_OffsetPtr4> m_StateMachineArray;
    S_OffsetPtr15 m_Values;
    S_OffsetPtr16 m_DefaultValues;
};
inline void rd(Rd&r,S_ControllerConstant&v){rd(r,v.m_LayerArray);rd(r,v.m_StateMachineArray);rd(r,v.m_Values);rd(r,v.m_DefaultValues);}
template<class F> void refs(S_ControllerConstant&,F&){}
struct S_pair7 {
    u32 first{};
    std::string second;
};
inline void rd(Rd&r,S_pair7&v){rd(r,v.first);rd(r,v.second);r.al();}
template<class F> void refs(S_pair7&,F&){}
struct S_StateKey {
    u32 m_StateID{};
    i32 m_LayerIndex{};
};
inline void rd(Rd&r,S_StateKey&v){rd(r,v.m_StateID);rd(r,v.m_LayerIndex);}
template<class F> void refs(S_StateKey&,F&){}
struct S_StateRange {
    u32 m_StartIndex{};
    u32 m_Count{};
};
inline void rd(Rd&r,S_StateRange&v){rd(r,v.m_StartIndex);rd(r,v.m_Count);}
template<class F> void refs(S_StateRange&,F&){}
struct S_pair8 {
    S_StateKey first;
    S_StateRange second;
};
inline void rd(Rd&r,S_pair8&v){rd(r,v.first);rd(r,v.second);}
template<class F> void refs(S_pair8&,F&){}
struct S_StateMachineBehaviourVectorDescription {
    std::vector<S_pair8> m_StateMachineBehaviourRanges;
    std::vector<u32> m_StateMachineBehaviourIndices;
};
inline void rd(Rd&r,S_StateMachineBehaviourVectorDescription&v){rd(r,v.m_StateMachineBehaviourRanges);rd(r,v.m_StateMachineBehaviourIndices);r.al();}
template<class F> void refs(S_StateMachineBehaviourVectorDescription&,F&){}
struct N_AnimatorController {
    std::string m_Name;
    u32 m_ControllerSize{};
    S_ControllerConstant m_Controller;
    std::vector<S_pair7> m_TOS;
    std::vector<Obj*> m_AnimationClips;
    S_StateMachineBehaviourVectorDescription m_StateMachineBehaviourVectorDescription;
    std::vector<Obj*> m_StateMachineBehaviours;
    u8 m_MultiThreadedStateMachine{};
};
inline void rd(Rd&r,N_AnimatorController&v){rd(r,v.m_Name);r.al();rd(r,v.m_ControllerSize);rd(r,v.m_Controller);rd(r,v.m_TOS);rd(r,v.m_AnimationClips);r.al();rd(r,v.m_StateMachineBehaviourVectorDescription);rd(r,v.m_StateMachineBehaviours);r.al();rd(r,v.m_MultiThreadedStateMachine);r.al();}
template<class F> void refs(N_AnimatorController&v,F&f){refs(v.m_AnimationClips,f);refs(v.m_StateMachineBehaviours,f);}
struct N_Animator {
    Obj* m_GameObject{};
    u8 m_Enabled{};
    Obj* m_Avatar{};
    Obj* m_Controller{};
    i32 m_CullingMode{};
    i32 m_UpdateMode{};
    u8 m_ApplyRootMotion{};
    u8 m_LinearVelocityBlending{};
    u8 m_StabilizeFeet{};
    u8 m_AnimatePhysics{};
    u8 m_HasTransformHierarchy{};
    u8 m_AllowConstantClipSamplingOptimization{};
    u8 m_KeepAnimatorStateOnDisable{};
    u8 m_WriteDefaultValuesOnDisable{};
};
inline void rd(Rd&r,N_Animator&v){rd(r,v.m_GameObject);rd(r,v.m_Enabled);r.al();rd(r,v.m_Avatar);rd(r,v.m_Controller);rd(r,v.m_CullingMode);rd(r,v.m_UpdateMode);rd(r,v.m_ApplyRootMotion);rd(r,v.m_LinearVelocityBlending);rd(r,v.m_StabilizeFeet);rd(r,v.m_AnimatePhysics);r.al();rd(r,v.m_HasTransformHierarchy);rd(r,v.m_AllowConstantClipSamplingOptimization);rd(r,v.m_KeepAnimatorStateOnDisable);rd(r,v.m_WriteDefaultValuesOnDisable);r.al();}
template<class F> void refs(N_Animator&v,F&f){refs(v.m_GameObject,f);refs(v.m_Avatar,f);refs(v.m_Controller,f);}
struct S_Gradient {
    Col key0{};
    Col key1{};
    Col key2{};
    Col key3{};
    Col key4{};
    Col key5{};
    Col key6{};
    Col key7{};
    u16 ctime0{};
    u16 ctime1{};
    u16 ctime2{};
    u16 ctime3{};
    u16 ctime4{};
    u16 ctime5{};
    u16 ctime6{};
    u16 ctime7{};
    u16 atime0{};
    u16 atime1{};
    u16 atime2{};
    u16 atime3{};
    u16 atime4{};
    u16 atime5{};
    u16 atime6{};
    u16 atime7{};
    u8 m_Mode{};
    i8 m_ColorSpace{};
    u8 m_NumColorKeys{};
    u8 m_NumAlphaKeys{};
};
inline void rd(Rd&r,S_Gradient&v){rd(r,v.key0);rd(r,v.key1);rd(r,v.key2);rd(r,v.key3);rd(r,v.key4);rd(r,v.key5);rd(r,v.key6);rd(r,v.key7);rd(r,v.ctime0);rd(r,v.ctime1);rd(r,v.ctime2);rd(r,v.ctime3);rd(r,v.ctime4);rd(r,v.ctime5);rd(r,v.ctime6);rd(r,v.ctime7);rd(r,v.atime0);rd(r,v.atime1);rd(r,v.atime2);rd(r,v.atime3);rd(r,v.atime4);rd(r,v.atime5);rd(r,v.atime6);rd(r,v.atime7);rd(r,v.m_Mode);rd(r,v.m_ColorSpace);rd(r,v.m_NumColorKeys);rd(r,v.m_NumAlphaKeys);r.al();}
template<class F> void refs(S_Gradient&,F&){}
struct S_LineParameters {
    float widthMultiplier{};
    S_AnimationCurve3 widthCurve;
    S_Gradient colorGradient;
    i32 numCornerVertices{};
    i32 numCapVertices{};
    i32 alignment{};
    i32 textureMode{};
    V2 textureScale{};
    float shadowBias{};
    u8 generateLightingData{};
};
inline void rd(Rd&r,S_LineParameters&v){rd(r,v.widthMultiplier);rd(r,v.widthCurve);rd(r,v.colorGradient);rd(r,v.numCornerVertices);rd(r,v.numCapVertices);rd(r,v.alignment);rd(r,v.textureMode);rd(r,v.textureScale);rd(r,v.shadowBias);rd(r,v.generateLightingData);r.al();}
template<class F> void refs(S_LineParameters&,F&){}
struct N_TrailRenderer {
    Obj* m_GameObject{};
    u8 m_Enabled{};
    u8 m_CastShadows{};
    u8 m_ReceiveShadows{};
    u8 m_DynamicOccludee{};
    u8 m_StaticShadowCaster{};
    u8 m_MotionVectors{};
    u8 m_LightProbeUsage{};
    u8 m_ReflectionProbeUsage{};
    u8 m_RayTracingMode{};
    u8 m_RayTraceProcedural{};
    u8 m_RayTracingAccelStructBuildFlagsOverride{};
    u8 m_RayTracingAccelStructBuildFlags{};
    u8 m_SmallMeshCulling{};
    i16 m_ForceMeshLod{};
    float m_MeshLodSelectionBias{};
    u32 m_RenderingLayerMask{};
    i32 m_RendererPriority{};
    u16 m_LightmapIndex{};
    u16 m_LightmapIndexDynamic{};
    V4 m_LightmapTilingOffset{};
    V4 m_LightmapTilingOffsetDynamic{};
    std::vector<Obj*> m_Materials;
    S_StaticBatchInfo m_StaticBatchInfo;
    Obj* m_StaticBatchRoot{};
    Obj* m_ProbeAnchor{};
    Obj* m_LightProbeVolumeOverride{};
    i32 m_SortingLayerID{};
    i16 m_SortingLayer{};
    i16 m_SortingOrder{};
    i32 m_MaskInteraction{};
    float m_Time{};
    S_LineParameters m_Parameters;
    float m_MinVertexDistance{};
    u8 m_Autodestruct{};
    u8 m_Emitting{};
    u8 m_ApplyActiveColorSpace{};
};
inline void rd(Rd&r,N_TrailRenderer&v){rd(r,v.m_GameObject);rd(r,v.m_Enabled);rd(r,v.m_CastShadows);rd(r,v.m_ReceiveShadows);rd(r,v.m_DynamicOccludee);rd(r,v.m_StaticShadowCaster);rd(r,v.m_MotionVectors);rd(r,v.m_LightProbeUsage);rd(r,v.m_ReflectionProbeUsage);rd(r,v.m_RayTracingMode);rd(r,v.m_RayTraceProcedural);rd(r,v.m_RayTracingAccelStructBuildFlagsOverride);rd(r,v.m_RayTracingAccelStructBuildFlags);rd(r,v.m_SmallMeshCulling);r.al();rd(r,v.m_ForceMeshLod);r.al();rd(r,v.m_MeshLodSelectionBias);rd(r,v.m_RenderingLayerMask);rd(r,v.m_RendererPriority);rd(r,v.m_LightmapIndex);rd(r,v.m_LightmapIndexDynamic);rd(r,v.m_LightmapTilingOffset);rd(r,v.m_LightmapTilingOffsetDynamic);rd(r,v.m_Materials);r.al();rd(r,v.m_StaticBatchInfo);rd(r,v.m_StaticBatchRoot);rd(r,v.m_ProbeAnchor);rd(r,v.m_LightProbeVolumeOverride);r.al();rd(r,v.m_SortingLayerID);rd(r,v.m_SortingLayer);rd(r,v.m_SortingOrder);r.al();rd(r,v.m_MaskInteraction);r.al();rd(r,v.m_Time);rd(r,v.m_Parameters);rd(r,v.m_MinVertexDistance);rd(r,v.m_Autodestruct);rd(r,v.m_Emitting);rd(r,v.m_ApplyActiveColorSpace);}
template<class F> void refs(N_TrailRenderer&v,F&f){refs(v.m_GameObject,f);refs(v.m_Materials,f);refs(v.m_StaticBatchRoot,f);refs(v.m_ProbeAnchor,f);refs(v.m_LightProbeVolumeOverride,f);}
struct S_ShadowSettings {
    i32 m_Type{};
    i32 m_Resolution{};
    i32 m_CustomResolution{};
    float m_Strength{};
    float m_Bias{};
    float m_NormalBias{};
    float m_NearPlane{};
    M4 m_CullingMatrixOverride{};
    u8 m_UseCullingMatrixOverride{};
};
inline void rd(Rd&r,S_ShadowSettings&v){rd(r,v.m_Type);rd(r,v.m_Resolution);rd(r,v.m_CustomResolution);rd(r,v.m_Strength);rd(r,v.m_Bias);rd(r,v.m_NormalBias);rd(r,v.m_NearPlane);rd(r,v.m_CullingMatrixOverride);rd(r,v.m_UseCullingMatrixOverride);r.al();}
template<class F> void refs(S_ShadowSettings&,F&){}
struct S_LightmapBakeMode {
    i32 lightmapBakeType{};
    i32 mixedLightingMode{};
};
inline void rd(Rd&r,S_LightmapBakeMode&v){rd(r,v.lightmapBakeType);rd(r,v.mixedLightingMode);}
template<class F> void refs(S_LightmapBakeMode&,F&){}
struct S_LightBakingOutput {
    i32 probeOcclusionLightIndex{};
    i32 occlusionMaskChannel{};
    S_LightmapBakeMode lightmapBakeMode;
    u8 isBaked{};
};
inline void rd(Rd&r,S_LightBakingOutput&v){rd(r,v.probeOcclusionLightIndex);rd(r,v.occlusionMaskChannel);rd(r,v.lightmapBakeMode);rd(r,v.isBaked);r.al();}
template<class F> void refs(S_LightBakingOutput&,F&){}
struct N_Light {
    Obj* m_GameObject{};
    u8 m_Enabled{};
    i32 m_Type{};
    Col m_Color{};
    float m_Intensity{};
    float m_Range{};
    float m_SpotAngle{};
    float m_InnerSpotAngle{};
    V2 m_CookieSize2D{};
    S_ShadowSettings m_Shadows;
    Obj* m_Cookie{};
    u8 m_DrawHalo{};
    S_LightBakingOutput m_BakingOutput;
    Obj* m_Flare{};
    i32 m_RenderMode{};
    S_BitField m_CullingMask;
    u32 m_RenderingLayerMask{};
    i32 m_Lightmapping{};
    i32 m_LightShadowCasterMode{};
    V2 m_AreaSize{};
    float m_BounceIntensity{};
    float m_ColorTemperature{};
    u8 m_UseColorTemperature{};
    V4 m_BoundingSphereOverride{};
    u8 m_UseBoundingSphereOverride{};
    u8 m_UseViewFrustumForShadowCasterCull{};
    u8 m_ForceVisible{};
    i32 m_LightUnit{};
    float m_LuxAtDistance{};
    u8 m_EnableSpotReflector{};
};
inline void rd(Rd&r,N_Light&v){rd(r,v.m_GameObject);rd(r,v.m_Enabled);r.al();rd(r,v.m_Type);rd(r,v.m_Color);rd(r,v.m_Intensity);rd(r,v.m_Range);rd(r,v.m_SpotAngle);rd(r,v.m_InnerSpotAngle);rd(r,v.m_CookieSize2D);rd(r,v.m_Shadows);rd(r,v.m_Cookie);rd(r,v.m_DrawHalo);r.al();rd(r,v.m_BakingOutput);rd(r,v.m_Flare);rd(r,v.m_RenderMode);rd(r,v.m_CullingMask);rd(r,v.m_RenderingLayerMask);rd(r,v.m_Lightmapping);rd(r,v.m_LightShadowCasterMode);rd(r,v.m_AreaSize);rd(r,v.m_BounceIntensity);rd(r,v.m_ColorTemperature);rd(r,v.m_UseColorTemperature);r.al();rd(r,v.m_BoundingSphereOverride);rd(r,v.m_UseBoundingSphereOverride);rd(r,v.m_UseViewFrustumForShadowCasterCull);rd(r,v.m_ForceVisible);r.al();rd(r,v.m_LightUnit);rd(r,v.m_LuxAtDistance);rd(r,v.m_EnableSpotReflector);r.al();}
template<class F> void refs(N_Light&v,F&f){refs(v.m_GameObject,f);refs(v.m_Cookie,f);refs(v.m_Flare,f);}
struct N_Animation {
    Obj* m_GameObject{};
    u8 m_Enabled{};
    Obj* m_Animation{};
    std::vector<Obj*> m_Animations;
    i32 m_WrapMode{};
    u8 m_PlayAutomatically{};
    u8 m_AnimatePhysics{};
    i32 m_UpdateMode{};
    i32 m_CullingType{};
};
inline void rd(Rd&r,N_Animation&v){rd(r,v.m_GameObject);rd(r,v.m_Enabled);r.al();rd(r,v.m_Animation);rd(r,v.m_Animations);r.al();rd(r,v.m_WrapMode);rd(r,v.m_PlayAutomatically);rd(r,v.m_AnimatePhysics);r.al();rd(r,v.m_UpdateMode);rd(r,v.m_CullingType);}
template<class F> void refs(N_Animation&v,F&f){refs(v.m_GameObject,f);refs(v.m_Animation,f);refs(v.m_Animations,f);}
struct S_Hash128 {
    u8 bytes_0{};
    u8 bytes_1{};
    u8 bytes_2{};
    u8 bytes_3{};
    u8 bytes_4{};
    u8 bytes_5{};
    u8 bytes_6{};
    u8 bytes_7{};
    u8 bytes_8{};
    u8 bytes_9{};
    u8 bytes_10{};
    u8 bytes_11{};
    u8 bytes_12{};
    u8 bytes_13{};
    u8 bytes_14{};
    u8 bytes_15{};
};
inline void rd(Rd&r,S_Hash128&v){rd(r,v.bytes_0);rd(r,v.bytes_1);rd(r,v.bytes_2);rd(r,v.bytes_3);rd(r,v.bytes_4);rd(r,v.bytes_5);rd(r,v.bytes_6);rd(r,v.bytes_7);rd(r,v.bytes_8);rd(r,v.bytes_9);rd(r,v.bytes_10);rd(r,v.bytes_11);rd(r,v.bytes_12);rd(r,v.bytes_13);rd(r,v.bytes_14);rd(r,v.bytes_15);}
template<class F> void refs(S_Hash128&,F&){}
struct N_MonoScript {
    std::string m_Name;
    i32 m_ExecutionOrder{};
    S_Hash128 m_PropertiesHash;
    std::string m_ClassName;
    std::string m_Namespace;
    std::string m_AssemblyName;
};
inline void rd(Rd&r,N_MonoScript&v){rd(r,v.m_Name);r.al();rd(r,v.m_ExecutionOrder);rd(r,v.m_PropertiesHash);rd(r,v.m_ClassName);r.al();rd(r,v.m_Namespace);r.al();rd(r,v.m_AssemblyName);r.al();}
template<class F> void refs(N_MonoScript&,F&){}
struct N_LineRenderer {
    Obj* m_GameObject{};
    u8 m_Enabled{};
    u8 m_CastShadows{};
    u8 m_ReceiveShadows{};
    u8 m_DynamicOccludee{};
    u8 m_StaticShadowCaster{};
    u8 m_MotionVectors{};
    u8 m_LightProbeUsage{};
    u8 m_ReflectionProbeUsage{};
    u8 m_RayTracingMode{};
    u8 m_RayTraceProcedural{};
    u8 m_RayTracingAccelStructBuildFlagsOverride{};
    u8 m_RayTracingAccelStructBuildFlags{};
    u8 m_SmallMeshCulling{};
    i16 m_ForceMeshLod{};
    float m_MeshLodSelectionBias{};
    u32 m_RenderingLayerMask{};
    i32 m_RendererPriority{};
    u16 m_LightmapIndex{};
    u16 m_LightmapIndexDynamic{};
    V4 m_LightmapTilingOffset{};
    V4 m_LightmapTilingOffsetDynamic{};
    std::vector<Obj*> m_Materials;
    S_StaticBatchInfo m_StaticBatchInfo;
    Obj* m_StaticBatchRoot{};
    Obj* m_ProbeAnchor{};
    Obj* m_LightProbeVolumeOverride{};
    i32 m_SortingLayerID{};
    i16 m_SortingLayer{};
    i16 m_SortingOrder{};
    i32 m_MaskInteraction{};
    std::vector<V3> m_Positions;
    S_LineParameters m_Parameters;
    u8 m_UseWorldSpace{};
    u8 m_Loop{};
    u8 m_ApplyActiveColorSpace{};
};
inline void rd(Rd&r,N_LineRenderer&v){rd(r,v.m_GameObject);rd(r,v.m_Enabled);rd(r,v.m_CastShadows);rd(r,v.m_ReceiveShadows);rd(r,v.m_DynamicOccludee);rd(r,v.m_StaticShadowCaster);rd(r,v.m_MotionVectors);rd(r,v.m_LightProbeUsage);rd(r,v.m_ReflectionProbeUsage);rd(r,v.m_RayTracingMode);rd(r,v.m_RayTraceProcedural);rd(r,v.m_RayTracingAccelStructBuildFlagsOverride);rd(r,v.m_RayTracingAccelStructBuildFlags);rd(r,v.m_SmallMeshCulling);r.al();rd(r,v.m_ForceMeshLod);r.al();rd(r,v.m_MeshLodSelectionBias);rd(r,v.m_RenderingLayerMask);rd(r,v.m_RendererPriority);rd(r,v.m_LightmapIndex);rd(r,v.m_LightmapIndexDynamic);rd(r,v.m_LightmapTilingOffset);rd(r,v.m_LightmapTilingOffsetDynamic);rd(r,v.m_Materials);r.al();rd(r,v.m_StaticBatchInfo);rd(r,v.m_StaticBatchRoot);rd(r,v.m_ProbeAnchor);rd(r,v.m_LightProbeVolumeOverride);r.al();rd(r,v.m_SortingLayerID);rd(r,v.m_SortingLayer);rd(r,v.m_SortingOrder);r.al();rd(r,v.m_MaskInteraction);r.al();rd(r,v.m_Positions);r.al();rd(r,v.m_Parameters);rd(r,v.m_UseWorldSpace);rd(r,v.m_Loop);rd(r,v.m_ApplyActiveColorSpace);}
template<class F> void refs(N_LineRenderer&v,F&f){refs(v.m_GameObject,f);refs(v.m_Materials,f);refs(v.m_StaticBatchRoot,f);refs(v.m_ProbeAnchor,f);refs(v.m_LightProbeVolumeOverride,f);}
struct S_CharacterInfo {
    u32 index{};
    S_Rectf uv;
    S_Rectf vert;
    float advance{};
    u8 flipped{};
};
inline void rd(Rd&r,S_CharacterInfo&v){rd(r,v.index);rd(r,v.uv);rd(r,v.vert);rd(r,v.advance);rd(r,v.flipped);r.al();}
template<class F> void refs(S_CharacterInfo&,F&){}
struct S_pair10 {
    u16 first{};
    u16 second{};
};
inline void rd(Rd&r,S_pair10&v){rd(r,v.first);rd(r,v.second);}
template<class F> void refs(S_pair10&,F&){}
struct S_pair9 {
    S_pair10 first;
    float second{};
};
inline void rd(Rd&r,S_pair9&v){rd(r,v.first);rd(r,v.second);}
template<class F> void refs(S_pair9&,F&){}
struct N_Font {
    std::string m_Name;
    float m_LineSpacing{};
    Obj* m_DefaultMaterial{};
    float m_FontSize{};
    Obj* m_Texture{};
    i32 m_AsciiStartOffset{};
    float m_Tracking{};
    i32 m_CharacterSpacing{};
    i32 m_CharacterPadding{};
    i32 m_ConvertCase{};
    std::vector<S_CharacterInfo> m_CharacterRects;
    std::vector<S_pair9> m_KerningValues;
    float m_PixelScale{};
    std::vector<i8> m_FontData;
    float m_Ascent{};
    float m_Descent{};
    u32 m_DefaultStyle{};
    std::vector<std::string> m_FontNames;
    std::vector<Obj*> m_FallbackFonts;
    i32 m_FontRenderingMode{};
    u8 m_UseLegacyBoundsCalculation{};
    u8 m_ShouldRoundAdvanceValue{};
};
inline void rd(Rd&r,N_Font&v){rd(r,v.m_Name);r.al();rd(r,v.m_LineSpacing);rd(r,v.m_DefaultMaterial);rd(r,v.m_FontSize);rd(r,v.m_Texture);r.al();rd(r,v.m_AsciiStartOffset);rd(r,v.m_Tracking);rd(r,v.m_CharacterSpacing);rd(r,v.m_CharacterPadding);rd(r,v.m_ConvertCase);rd(r,v.m_CharacterRects);r.al();rd(r,v.m_KerningValues);rd(r,v.m_PixelScale);r.al();rd(r,v.m_FontData);r.al();rd(r,v.m_Ascent);rd(r,v.m_Descent);rd(r,v.m_DefaultStyle);rd(r,v.m_FontNames);r.al();rd(r,v.m_FallbackFonts);r.al();rd(r,v.m_FontRenderingMode);rd(r,v.m_UseLegacyBoundsCalculation);rd(r,v.m_ShouldRoundAdvanceValue);}
template<class F> void refs(N_Font&v,F&f){refs(v.m_DefaultMaterial,f);refs(v.m_Texture,f);refs(v.m_FallbackFonts,f);}
struct N_SphereCollider {
    Obj* m_GameObject{};
    Obj* m_Material{};
    S_BitField m_IncludeLayers;
    S_BitField m_ExcludeLayers;
    i32 m_LayerOverridePriority{};
    u8 m_IsTrigger{};
    u8 m_ProvidesContacts{};
    u8 m_Enabled{};
    float m_Radius{};
    V3 m_Center{};
};
inline void rd(Rd&r,N_SphereCollider&v){rd(r,v.m_GameObject);rd(r,v.m_Material);rd(r,v.m_IncludeLayers);rd(r,v.m_ExcludeLayers);rd(r,v.m_LayerOverridePriority);rd(r,v.m_IsTrigger);rd(r,v.m_ProvidesContacts);r.al();rd(r,v.m_Enabled);r.al();rd(r,v.m_Radius);rd(r,v.m_Center);}
template<class F> void refs(N_SphereCollider&v,F&f){refs(v.m_GameObject,f);refs(v.m_Material,f);}
struct N_SkinnedMeshRenderer {
    Obj* m_GameObject{};
    u8 m_Enabled{};
    u8 m_CastShadows{};
    u8 m_ReceiveShadows{};
    u8 m_DynamicOccludee{};
    u8 m_StaticShadowCaster{};
    u8 m_MotionVectors{};
    u8 m_LightProbeUsage{};
    u8 m_ReflectionProbeUsage{};
    u8 m_RayTracingMode{};
    u8 m_RayTraceProcedural{};
    u8 m_RayTracingAccelStructBuildFlagsOverride{};
    u8 m_RayTracingAccelStructBuildFlags{};
    u8 m_SmallMeshCulling{};
    i16 m_ForceMeshLod{};
    float m_MeshLodSelectionBias{};
    u32 m_RenderingLayerMask{};
    i32 m_RendererPriority{};
    u16 m_LightmapIndex{};
    u16 m_LightmapIndexDynamic{};
    V4 m_LightmapTilingOffset{};
    V4 m_LightmapTilingOffsetDynamic{};
    std::vector<Obj*> m_Materials;
    S_StaticBatchInfo m_StaticBatchInfo;
    Obj* m_StaticBatchRoot{};
    Obj* m_ProbeAnchor{};
    Obj* m_LightProbeVolumeOverride{};
    i32 m_SortingLayerID{};
    i16 m_SortingLayer{};
    i16 m_SortingOrder{};
    i32 m_MaskInteraction{};
    i32 m_Quality{};
    u8 m_UpdateWhenOffscreen{};
    u8 m_SkinnedMotionVectors{};
    Obj* m_Mesh{};
    std::vector<Obj*> m_Bones;
    std::vector<float> m_BlendShapeWeights;
    Obj* m_RootBone{};
    S_AABB m_AABB;
    u8 m_DirtyAABB{};
};
inline void rd(Rd&r,N_SkinnedMeshRenderer&v){rd(r,v.m_GameObject);rd(r,v.m_Enabled);rd(r,v.m_CastShadows);rd(r,v.m_ReceiveShadows);rd(r,v.m_DynamicOccludee);rd(r,v.m_StaticShadowCaster);rd(r,v.m_MotionVectors);rd(r,v.m_LightProbeUsage);rd(r,v.m_ReflectionProbeUsage);rd(r,v.m_RayTracingMode);rd(r,v.m_RayTraceProcedural);rd(r,v.m_RayTracingAccelStructBuildFlagsOverride);rd(r,v.m_RayTracingAccelStructBuildFlags);rd(r,v.m_SmallMeshCulling);r.al();rd(r,v.m_ForceMeshLod);r.al();rd(r,v.m_MeshLodSelectionBias);rd(r,v.m_RenderingLayerMask);rd(r,v.m_RendererPriority);rd(r,v.m_LightmapIndex);rd(r,v.m_LightmapIndexDynamic);rd(r,v.m_LightmapTilingOffset);rd(r,v.m_LightmapTilingOffsetDynamic);rd(r,v.m_Materials);r.al();rd(r,v.m_StaticBatchInfo);rd(r,v.m_StaticBatchRoot);rd(r,v.m_ProbeAnchor);rd(r,v.m_LightProbeVolumeOverride);r.al();rd(r,v.m_SortingLayerID);rd(r,v.m_SortingLayer);rd(r,v.m_SortingOrder);r.al();rd(r,v.m_MaskInteraction);r.al();rd(r,v.m_Quality);rd(r,v.m_UpdateWhenOffscreen);rd(r,v.m_SkinnedMotionVectors);r.al();rd(r,v.m_Mesh);rd(r,v.m_Bones);r.al();rd(r,v.m_BlendShapeWeights);r.al();rd(r,v.m_RootBone);rd(r,v.m_AABB);rd(r,v.m_DirtyAABB);r.al();}
template<class F> void refs(N_SkinnedMeshRenderer&v,F&f){refs(v.m_GameObject,f);refs(v.m_Materials,f);refs(v.m_StaticBatchRoot,f);refs(v.m_ProbeAnchor,f);refs(v.m_LightProbeVolumeOverride,f);refs(v.m_Mesh,f);refs(v.m_Bones,f);refs(v.m_RootBone,f);}
struct S_AssetInfo {
    i32 preloadIndex{};
    i32 preloadSize{};
    Obj* asset{};
};
inline void rd(Rd&r,S_AssetInfo&v){rd(r,v.preloadIndex);rd(r,v.preloadSize);rd(r,v.asset);}
template<class F> void refs(S_AssetInfo&v,F&f){refs(v.asset,f);}
struct S_pair11 {
    std::string first;
    S_AssetInfo second;
};
inline void rd(Rd&r,S_pair11&v){rd(r,v.first);r.al();rd(r,v.second);}
template<class F> void refs(S_pair11&v,F&f){refs(v.second,f);}
struct N_AssetBundle {
    std::string m_Name;
    std::vector<Obj*> m_PreloadTable;
    std::vector<S_pair11> m_Container;
    S_AssetInfo m_MainAsset;
    u32 m_RuntimeCompatibility{};
    std::string m_AssetBundleName;
    std::vector<std::string> m_Dependencies;
    u8 m_IsStreamedSceneAssetBundle{};
    i32 m_ExplicitDataLayout{};
    i32 m_PathFlags{};
    std::vector<S_pair> m_SceneHashes;
};
inline void rd(Rd&r,N_AssetBundle&v){rd(r,v.m_Name);r.al();rd(r,v.m_PreloadTable);r.al();rd(r,v.m_Container);rd(r,v.m_MainAsset);rd(r,v.m_RuntimeCompatibility);rd(r,v.m_AssetBundleName);r.al();rd(r,v.m_Dependencies);r.al();rd(r,v.m_IsStreamedSceneAssetBundle);r.al();rd(r,v.m_ExplicitDataLayout);rd(r,v.m_PathFlags);rd(r,v.m_SceneHashes);}
template<class F> void refs(N_AssetBundle&v,F&f){refs(v.m_PreloadTable,f);refs(v.m_Container,f);refs(v.m_MainAsset,f);}
struct S_pair12 {
    std::string first;
    Obj* second{};
};
inline void rd(Rd&r,S_pair12&v){rd(r,v.first);r.al();rd(r,v.second);}
template<class F> void refs(S_pair12&v,F&f){refs(v.second,f);}
struct S_ResourceManager_Dependency {
    Obj* m_Object{};
    std::vector<Obj*> m_Dependencies;
};
inline void rd(Rd&r,S_ResourceManager_Dependency&v){rd(r,v.m_Object);rd(r,v.m_Dependencies);r.al();}
template<class F> void refs(S_ResourceManager_Dependency&v,F&f){refs(v.m_Object,f);refs(v.m_Dependencies,f);}
struct N_ResourceManager {
    std::vector<S_pair12> m_Container;
    std::vector<S_ResourceManager_Dependency> m_DependentAssets;
};
inline void rd(Rd&r,N_ResourceManager&v){rd(r,v.m_Container);rd(r,v.m_DependentAssets);r.al();}
template<class F> void refs(N_ResourceManager&v,F&f){refs(v.m_Container,f);refs(v.m_DependentAssets,f);}
struct S_MinMaxCurve {
    u16 minMaxState{};
    float scalar{};
    float minScalar{};
    S_AnimationCurve3 maxCurve;
    S_AnimationCurve3 minCurve;
};
inline void rd(Rd&r,S_MinMaxCurve&v){rd(r,v.minMaxState);r.al();rd(r,v.scalar);rd(r,v.minScalar);rd(r,v.maxCurve);rd(r,v.minCurve);}
template<class F> void refs(S_MinMaxCurve&,F&){}
struct S_MinMaxGradient {
    u16 minMaxState{};
    Col minColor{};
    Col maxColor{};
    S_Gradient maxGradient;
    S_Gradient minGradient;
};
inline void rd(Rd&r,S_MinMaxGradient&v){rd(r,v.minMaxState);r.al();rd(r,v.minColor);rd(r,v.maxColor);rd(r,v.maxGradient);rd(r,v.minGradient);}
template<class F> void refs(S_MinMaxGradient&,F&){}
struct S_InitialModule {
    u8 enabled{};
    S_MinMaxCurve startLifetime;
    S_MinMaxCurve startSpeed;
    S_MinMaxGradient startColor;
    S_MinMaxCurve startSize;
    S_MinMaxCurve startSizeY;
    S_MinMaxCurve startSizeZ;
    S_MinMaxCurve startRotationX;
    S_MinMaxCurve startRotationY;
    S_MinMaxCurve startRotation;
    float randomizeRotationDirection{};
    i32 gravitySource{};
    i32 maxNumParticles{};
    V3 customEmitterVelocity{};
    u8 size3D{};
    u8 rotation3D{};
    S_MinMaxCurve gravityModifier;
};
inline void rd(Rd&r,S_InitialModule&v){rd(r,v.enabled);r.al();rd(r,v.startLifetime);rd(r,v.startSpeed);rd(r,v.startColor);rd(r,v.startSize);rd(r,v.startSizeY);rd(r,v.startSizeZ);rd(r,v.startRotationX);rd(r,v.startRotationY);rd(r,v.startRotation);rd(r,v.randomizeRotationDirection);rd(r,v.gravitySource);rd(r,v.maxNumParticles);rd(r,v.customEmitterVelocity);rd(r,v.size3D);rd(r,v.rotation3D);r.al();rd(r,v.gravityModifier);}
template<class F> void refs(S_InitialModule&,F&){}
struct S_MultiModeParameter {
    i32 mode{};
    float spread{};
    S_MinMaxCurve speed;
};
inline void rd(Rd&r,S_MultiModeParameter&v){rd(r,v.mode);rd(r,v.spread);rd(r,v.speed);}
template<class F> void refs(S_MultiModeParameter&,F&){}
struct S_MultiModeParameter2 {
    float value{};
    i32 mode{};
    float spread{};
    S_MinMaxCurve speed;
};
inline void rd(Rd&r,S_MultiModeParameter2&v){rd(r,v.value);rd(r,v.mode);rd(r,v.spread);rd(r,v.speed);}
template<class F> void refs(S_MultiModeParameter2&,F&){}
struct S_ShapeModule {
    u8 enabled{};
    i32 type{};
    float angle{};
    float length{};
    V3 boxThickness{};
    float radiusThickness{};
    float donutRadius{};
    V3 m_Position{};
    V3 m_Rotation{};
    V3 m_Scale{};
    i32 placementMode{};
    i32 m_MeshMaterialIndex{};
    float m_MeshNormalOffset{};
    S_MultiModeParameter m_MeshSpawn;
    Obj* m_Mesh{};
    Obj* m_MeshRenderer{};
    Obj* m_SkinnedMeshRenderer{};
    Obj* m_Sprite{};
    Obj* m_SpriteRenderer{};
    u8 m_UseMeshMaterialIndex{};
    u8 m_UseMeshColors{};
    u8 alignToDirection{};
    Obj* m_Texture{};
    i32 m_TextureClipChannel{};
    float m_TextureClipThreshold{};
    i32 m_TextureUVChannel{};
    u8 m_TextureColorAffectsParticles{};
    u8 m_TextureAlphaAffectsParticles{};
    u8 m_TextureBilinearFiltering{};
    float randomDirectionAmount{};
    float sphericalDirectionAmount{};
    float randomPositionAmount{};
    S_MultiModeParameter2 radius;
    S_MultiModeParameter2 arc;
};
inline void rd(Rd&r,S_ShapeModule&v){rd(r,v.enabled);r.al();rd(r,v.type);rd(r,v.angle);rd(r,v.length);rd(r,v.boxThickness);rd(r,v.radiusThickness);rd(r,v.donutRadius);rd(r,v.m_Position);rd(r,v.m_Rotation);rd(r,v.m_Scale);rd(r,v.placementMode);rd(r,v.m_MeshMaterialIndex);rd(r,v.m_MeshNormalOffset);rd(r,v.m_MeshSpawn);rd(r,v.m_Mesh);rd(r,v.m_MeshRenderer);rd(r,v.m_SkinnedMeshRenderer);rd(r,v.m_Sprite);rd(r,v.m_SpriteRenderer);rd(r,v.m_UseMeshMaterialIndex);rd(r,v.m_UseMeshColors);rd(r,v.alignToDirection);r.al();rd(r,v.m_Texture);rd(r,v.m_TextureClipChannel);rd(r,v.m_TextureClipThreshold);rd(r,v.m_TextureUVChannel);rd(r,v.m_TextureColorAffectsParticles);rd(r,v.m_TextureAlphaAffectsParticles);rd(r,v.m_TextureBilinearFiltering);r.al();rd(r,v.randomDirectionAmount);rd(r,v.sphericalDirectionAmount);rd(r,v.randomPositionAmount);rd(r,v.radius);rd(r,v.arc);}
template<class F> void refs(S_ShapeModule&v,F&f){refs(v.m_Mesh,f);refs(v.m_MeshRenderer,f);refs(v.m_SkinnedMeshRenderer,f);refs(v.m_Sprite,f);refs(v.m_SpriteRenderer,f);refs(v.m_Texture,f);}
struct S_ParticleSystemEmissionBurst {
    float time{};
    S_MinMaxCurve countCurve;
    i32 cycleCount{};
    float repeatInterval{};
    float probability{};
};
inline void rd(Rd&r,S_ParticleSystemEmissionBurst&v){rd(r,v.time);rd(r,v.countCurve);rd(r,v.cycleCount);rd(r,v.repeatInterval);rd(r,v.probability);}
template<class F> void refs(S_ParticleSystemEmissionBurst&,F&){}
struct S_EmissionModule {
    u8 enabled{};
    S_MinMaxCurve rateOverTime;
    S_MinMaxCurve rateOverDistance;
    i32 m_BurstCount{};
    std::vector<S_ParticleSystemEmissionBurst> m_Bursts;
};
inline void rd(Rd&r,S_EmissionModule&v){rd(r,v.enabled);r.al();rd(r,v.rateOverTime);rd(r,v.rateOverDistance);rd(r,v.m_BurstCount);r.al();rd(r,v.m_Bursts);r.al();}
template<class F> void refs(S_EmissionModule&,F&){}
struct S_SizeModule {
    u8 enabled{};
    S_MinMaxCurve curve;
    S_MinMaxCurve y;
    S_MinMaxCurve z;
    u8 separateAxes{};
};
inline void rd(Rd&r,S_SizeModule&v){rd(r,v.enabled);r.al();rd(r,v.curve);rd(r,v.y);rd(r,v.z);rd(r,v.separateAxes);r.al();}
template<class F> void refs(S_SizeModule&,F&){}
struct S_RotationModule {
    u8 enabled{};
    S_MinMaxCurve x;
    S_MinMaxCurve y;
    S_MinMaxCurve curve;
    u8 separateAxes{};
};
inline void rd(Rd&r,S_RotationModule&v){rd(r,v.enabled);r.al();rd(r,v.x);rd(r,v.y);rd(r,v.curve);rd(r,v.separateAxes);r.al();}
template<class F> void refs(S_RotationModule&,F&){}
struct S_ColorModule {
    u8 enabled{};
    S_MinMaxGradient gradient;
};
inline void rd(Rd&r,S_ColorModule&v){rd(r,v.enabled);r.al();rd(r,v.gradient);}
template<class F> void refs(S_ColorModule&,F&){}
struct S_SpriteData {
    Obj* sprite{};
};
inline void rd(Rd&r,S_SpriteData&v){rd(r,v.sprite);}
template<class F> void refs(S_SpriteData&v,F&f){refs(v.sprite,f);}
struct S_UVModule {
    u8 enabled{};
    i32 mode{};
    i32 timeMode{};
    float fps{};
    S_MinMaxCurve frameOverTime;
    S_MinMaxCurve startFrame;
    V2 speedRange{};
    i32 tilesX{};
    i32 tilesY{};
    i32 animationType{};
    i32 rowIndex{};
    float cycles{};
    i32 uvChannelMask{};
    i32 rowMode{};
    std::vector<S_SpriteData> sprites;
    float flipU{};
    float flipV{};
};
inline void rd(Rd&r,S_UVModule&v){rd(r,v.enabled);r.al();rd(r,v.mode);rd(r,v.timeMode);rd(r,v.fps);rd(r,v.frameOverTime);rd(r,v.startFrame);rd(r,v.speedRange);rd(r,v.tilesX);rd(r,v.tilesY);rd(r,v.animationType);rd(r,v.rowIndex);rd(r,v.cycles);rd(r,v.uvChannelMask);rd(r,v.rowMode);rd(r,v.sprites);r.al();rd(r,v.flipU);rd(r,v.flipV);}
template<class F> void refs(S_UVModule&v,F&f){refs(v.sprites,f);}
struct S_VelocityModule {
    u8 enabled{};
    S_MinMaxCurve x;
    S_MinMaxCurve y;
    S_MinMaxCurve z;
    S_MinMaxCurve orbitalX;
    S_MinMaxCurve orbitalY;
    S_MinMaxCurve orbitalZ;
    S_MinMaxCurve orbitalOffsetX;
    S_MinMaxCurve orbitalOffsetY;
    S_MinMaxCurve orbitalOffsetZ;
    S_MinMaxCurve radial;
    S_MinMaxCurve speedModifier;
    u8 inWorldSpace{};
};
inline void rd(Rd&r,S_VelocityModule&v){rd(r,v.enabled);r.al();rd(r,v.x);rd(r,v.y);rd(r,v.z);rd(r,v.orbitalX);rd(r,v.orbitalY);rd(r,v.orbitalZ);rd(r,v.orbitalOffsetX);rd(r,v.orbitalOffsetY);rd(r,v.orbitalOffsetZ);rd(r,v.radial);rd(r,v.speedModifier);rd(r,v.inWorldSpace);r.al();}
template<class F> void refs(S_VelocityModule&,F&){}
struct S_InheritVelocityModule {
    u8 enabled{};
    i32 m_Mode{};
    S_MinMaxCurve m_Curve;
};
inline void rd(Rd&r,S_InheritVelocityModule&v){rd(r,v.enabled);r.al();rd(r,v.m_Mode);rd(r,v.m_Curve);}
template<class F> void refs(S_InheritVelocityModule&,F&){}
struct S_LifetimeByEmitterSpeedModule {
    u8 enabled{};
    S_MinMaxCurve m_Curve;
    V2 m_Range{};
};
inline void rd(Rd&r,S_LifetimeByEmitterSpeedModule&v){rd(r,v.enabled);r.al();rd(r,v.m_Curve);rd(r,v.m_Range);}
template<class F> void refs(S_LifetimeByEmitterSpeedModule&,F&){}
struct S_ForceModule {
    u8 enabled{};
    S_MinMaxCurve x;
    S_MinMaxCurve y;
    S_MinMaxCurve z;
    u8 inWorldSpace{};
    u8 randomizePerFrame{};
};
inline void rd(Rd&r,S_ForceModule&v){rd(r,v.enabled);r.al();rd(r,v.x);rd(r,v.y);rd(r,v.z);rd(r,v.inWorldSpace);rd(r,v.randomizePerFrame);r.al();}
template<class F> void refs(S_ForceModule&,F&){}
struct S_ExternalForcesModule {
    u8 enabled{};
    S_MinMaxCurve multiplierCurve;
    i32 influenceFilter{};
    S_BitField influenceMask;
    std::vector<Obj*> influenceList;
};
inline void rd(Rd&r,S_ExternalForcesModule&v){rd(r,v.enabled);r.al();rd(r,v.multiplierCurve);rd(r,v.influenceFilter);rd(r,v.influenceMask);rd(r,v.influenceList);r.al();}
template<class F> void refs(S_ExternalForcesModule&v,F&f){refs(v.influenceList,f);}
struct S_ClampVelocityModule {
    u8 enabled{};
    S_MinMaxCurve x;
    S_MinMaxCurve y;
    S_MinMaxCurve z;
    S_MinMaxCurve magnitude;
    u8 separateAxis{};
    u8 inWorldSpace{};
    u8 multiplyDragByParticleSize{};
    u8 multiplyDragByParticleVelocity{};
    float dampen{};
    S_MinMaxCurve drag;
};
inline void rd(Rd&r,S_ClampVelocityModule&v){rd(r,v.enabled);r.al();rd(r,v.x);rd(r,v.y);rd(r,v.z);rd(r,v.magnitude);rd(r,v.separateAxis);rd(r,v.inWorldSpace);rd(r,v.multiplyDragByParticleSize);rd(r,v.multiplyDragByParticleVelocity);r.al();rd(r,v.dampen);rd(r,v.drag);}
template<class F> void refs(S_ClampVelocityModule&,F&){}
struct S_NoiseModule {
    u8 enabled{};
    S_MinMaxCurve strength;
    S_MinMaxCurve strengthY;
    S_MinMaxCurve strengthZ;
    u8 separateAxes{};
    float frequency{};
    u8 damping{};
    i32 octaves{};
    float octaveMultiplier{};
    float octaveScale{};
    i32 quality{};
    S_MinMaxCurve scrollSpeed;
    S_MinMaxCurve remap;
    S_MinMaxCurve remapY;
    S_MinMaxCurve remapZ;
    u8 remapEnabled{};
    S_MinMaxCurve positionAmount;
    S_MinMaxCurve rotationAmount;
    S_MinMaxCurve sizeAmount;
};
inline void rd(Rd&r,S_NoiseModule&v){rd(r,v.enabled);r.al();rd(r,v.strength);rd(r,v.strengthY);rd(r,v.strengthZ);rd(r,v.separateAxes);r.al();rd(r,v.frequency);rd(r,v.damping);r.al();rd(r,v.octaves);rd(r,v.octaveMultiplier);rd(r,v.octaveScale);rd(r,v.quality);rd(r,v.scrollSpeed);rd(r,v.remap);rd(r,v.remapY);rd(r,v.remapZ);rd(r,v.remapEnabled);r.al();rd(r,v.positionAmount);rd(r,v.rotationAmount);rd(r,v.sizeAmount);}
template<class F> void refs(S_NoiseModule&,F&){}
struct S_SizeBySpeedModule {
    u8 enabled{};
    S_MinMaxCurve curve;
    S_MinMaxCurve y;
    S_MinMaxCurve z;
    V2 range{};
    u8 separateAxes{};
};
inline void rd(Rd&r,S_SizeBySpeedModule&v){rd(r,v.enabled);r.al();rd(r,v.curve);rd(r,v.y);rd(r,v.z);rd(r,v.range);rd(r,v.separateAxes);r.al();}
template<class F> void refs(S_SizeBySpeedModule&,F&){}
struct S_RotationBySpeedModule {
    u8 enabled{};
    S_MinMaxCurve x;
    S_MinMaxCurve y;
    S_MinMaxCurve curve;
    u8 separateAxes{};
    V2 range{};
};
inline void rd(Rd&r,S_RotationBySpeedModule&v){rd(r,v.enabled);r.al();rd(r,v.x);rd(r,v.y);rd(r,v.curve);rd(r,v.separateAxes);r.al();rd(r,v.range);}
template<class F> void refs(S_RotationBySpeedModule&,F&){}
struct S_ColorBySpeedModule {
    u8 enabled{};
    S_MinMaxGradient gradient;
    V2 range{};
};
inline void rd(Rd&r,S_ColorBySpeedModule&v){rd(r,v.enabled);r.al();rd(r,v.gradient);rd(r,v.range);}
template<class F> void refs(S_ColorBySpeedModule&,F&){}
struct S_CollisionModule {
    u8 enabled{};
    i32 type{};
    i32 collisionMode{};
    float colliderForce{};
    u8 multiplyColliderForceByParticleSize{};
    u8 multiplyColliderForceByParticleSpeed{};
    u8 multiplyColliderForceByCollisionAngle{};
    std::vector<Obj*> m_Planes;
    S_MinMaxCurve m_Dampen;
    S_MinMaxCurve m_Bounce;
    S_MinMaxCurve m_EnergyLossOnCollision;
    float minKillSpeed{};
    float maxKillSpeed{};
    float radiusScale{};
    S_BitField collidesWith;
    i32 maxCollisionShapes{};
    i32 quality{};
    float voxelSize{};
    u8 collisionMessages{};
    u8 collidesWithDynamic{};
    u8 interiorCollisions{};
};
inline void rd(Rd&r,S_CollisionModule&v){rd(r,v.enabled);r.al();rd(r,v.type);rd(r,v.collisionMode);rd(r,v.colliderForce);rd(r,v.multiplyColliderForceByParticleSize);rd(r,v.multiplyColliderForceByParticleSpeed);rd(r,v.multiplyColliderForceByCollisionAngle);r.al();rd(r,v.m_Planes);r.al();rd(r,v.m_Dampen);rd(r,v.m_Bounce);rd(r,v.m_EnergyLossOnCollision);rd(r,v.minKillSpeed);rd(r,v.maxKillSpeed);rd(r,v.radiusScale);rd(r,v.collidesWith);rd(r,v.maxCollisionShapes);rd(r,v.quality);rd(r,v.voxelSize);rd(r,v.collisionMessages);rd(r,v.collidesWithDynamic);rd(r,v.interiorCollisions);r.al();}
template<class F> void refs(S_CollisionModule&v,F&f){refs(v.m_Planes,f);}
struct S_TriggerModule {
    u8 enabled{};
    i32 inside{};
    i32 outside{};
    i32 enter{};
    i32 exit{};
    i32 colliderQueryMode{};
    float radiusScale{};
    std::vector<Obj*> primitives;
};
inline void rd(Rd&r,S_TriggerModule&v){rd(r,v.enabled);r.al();rd(r,v.inside);rd(r,v.outside);rd(r,v.enter);rd(r,v.exit);rd(r,v.colliderQueryMode);rd(r,v.radiusScale);rd(r,v.primitives);r.al();}
template<class F> void refs(S_TriggerModule&v,F&f){refs(v.primitives,f);}
struct S_SubEmitterData {
    Obj* emitter{};
    i32 type{};
    i32 properties{};
    float emitProbability{};
};
inline void rd(Rd&r,S_SubEmitterData&v){rd(r,v.emitter);rd(r,v.type);rd(r,v.properties);rd(r,v.emitProbability);}
template<class F> void refs(S_SubEmitterData&v,F&f){refs(v.emitter,f);}
struct S_SubModule {
    u8 enabled{};
    std::vector<S_SubEmitterData> subEmitters;
};
inline void rd(Rd&r,S_SubModule&v){rd(r,v.enabled);r.al();rd(r,v.subEmitters);r.al();}
template<class F> void refs(S_SubModule&v,F&f){refs(v.subEmitters,f);}
struct S_LightsModule {
    u8 enabled{};
    float ratio{};
    Obj* light{};
    u8 randomDistribution{};
    u8 color{};
    u8 range{};
    u8 intensity{};
    S_MinMaxCurve rangeCurve;
    S_MinMaxCurve intensityCurve;
    i32 maxLights{};
};
inline void rd(Rd&r,S_LightsModule&v){rd(r,v.enabled);r.al();rd(r,v.ratio);rd(r,v.light);rd(r,v.randomDistribution);rd(r,v.color);rd(r,v.range);rd(r,v.intensity);rd(r,v.rangeCurve);rd(r,v.intensityCurve);rd(r,v.maxLights);}
template<class F> void refs(S_LightsModule&v,F&f){refs(v.light,f);}
struct S_TrailModule {
    u8 enabled{};
    i32 mode{};
    float ratio{};
    S_MinMaxCurve lifetime;
    float minVertexDistance{};
    i32 textureMode{};
    V2 textureScale{};
    i32 ribbonCount{};
    float shadowBias{};
    u8 worldSpace{};
    u8 dieWithParticles{};
    u8 sizeAffectsWidth{};
    u8 sizeAffectsLifetime{};
    u8 inheritParticleColor{};
    u8 generateLightingData{};
    u8 splitSubEmitterRibbons{};
    u8 attachRibbonsToTransform{};
    S_MinMaxGradient colorOverLifetime;
    S_MinMaxCurve widthOverTrail;
    S_MinMaxGradient colorOverTrail;
};
inline void rd(Rd&r,S_TrailModule&v){rd(r,v.enabled);r.al();rd(r,v.mode);rd(r,v.ratio);rd(r,v.lifetime);rd(r,v.minVertexDistance);rd(r,v.textureMode);rd(r,v.textureScale);rd(r,v.ribbonCount);rd(r,v.shadowBias);rd(r,v.worldSpace);rd(r,v.dieWithParticles);rd(r,v.sizeAffectsWidth);rd(r,v.sizeAffectsLifetime);rd(r,v.inheritParticleColor);rd(r,v.generateLightingData);rd(r,v.splitSubEmitterRibbons);rd(r,v.attachRibbonsToTransform);r.al();rd(r,v.colorOverLifetime);rd(r,v.widthOverTrail);rd(r,v.colorOverTrail);}
template<class F> void refs(S_TrailModule&,F&){}
struct S_CustomDataModule {
    u8 enabled{};
    i32 mode0{};
    i32 vectorComponentCount0{};
    S_MinMaxGradient color0;
    S_MinMaxCurve vector0_0;
    S_MinMaxCurve vector0_1;
    S_MinMaxCurve vector0_2;
    S_MinMaxCurve vector0_3;
    i32 mode1{};
    i32 vectorComponentCount1{};
    S_MinMaxGradient color1;
    S_MinMaxCurve vector1_0;
    S_MinMaxCurve vector1_1;
    S_MinMaxCurve vector1_2;
    S_MinMaxCurve vector1_3;
};
inline void rd(Rd&r,S_CustomDataModule&v){rd(r,v.enabled);r.al();rd(r,v.mode0);rd(r,v.vectorComponentCount0);rd(r,v.color0);rd(r,v.vector0_0);rd(r,v.vector0_1);rd(r,v.vector0_2);rd(r,v.vector0_3);rd(r,v.mode1);rd(r,v.vectorComponentCount1);rd(r,v.color1);rd(r,v.vector1_0);rd(r,v.vector1_1);rd(r,v.vector1_2);rd(r,v.vector1_3);}
template<class F> void refs(S_CustomDataModule&,F&){}
struct N_ParticleSystem {
    Obj* m_GameObject{};
    float lengthInSec{};
    float simulationSpeed{};
    i32 stopAction{};
    i32 cullingMode{};
    i32 ringBufferMode{};
    V2 ringBufferLoopRange{};
    i32 emitterVelocityMode{};
    u8 looping{};
    u8 prewarm{};
    u8 playOnAwake{};
    u8 useUnscaledTime{};
    u8 autoRandomSeed{};
    S_MinMaxCurve startDelay;
    i32 moveWithTransform{};
    Obj* moveWithCustomTransform{};
    i32 scalingMode{};
    i32 randomSeed{};
    S_InitialModule InitialModule;
    S_ShapeModule ShapeModule;
    S_EmissionModule EmissionModule;
    S_SizeModule SizeModule;
    S_RotationModule RotationModule;
    S_ColorModule ColorModule;
    S_UVModule UVModule;
    S_VelocityModule VelocityModule;
    S_InheritVelocityModule InheritVelocityModule;
    S_LifetimeByEmitterSpeedModule LifetimeByEmitterSpeedModule;
    S_ForceModule ForceModule;
    S_ExternalForcesModule ExternalForcesModule;
    S_ClampVelocityModule ClampVelocityModule;
    S_NoiseModule NoiseModule;
    S_SizeBySpeedModule SizeBySpeedModule;
    S_RotationBySpeedModule RotationBySpeedModule;
    S_ColorBySpeedModule ColorBySpeedModule;
    S_CollisionModule CollisionModule;
    S_TriggerModule TriggerModule;
    S_SubModule SubModule;
    S_LightsModule LightsModule;
    S_TrailModule TrailModule;
    S_CustomDataModule CustomDataModule;
};
inline void rd(Rd&r,N_ParticleSystem&v){rd(r,v.m_GameObject);rd(r,v.lengthInSec);rd(r,v.simulationSpeed);rd(r,v.stopAction);rd(r,v.cullingMode);rd(r,v.ringBufferMode);rd(r,v.ringBufferLoopRange);rd(r,v.emitterVelocityMode);rd(r,v.looping);rd(r,v.prewarm);rd(r,v.playOnAwake);rd(r,v.useUnscaledTime);rd(r,v.autoRandomSeed);r.al();rd(r,v.startDelay);r.al();rd(r,v.moveWithTransform);r.al();rd(r,v.moveWithCustomTransform);rd(r,v.scalingMode);rd(r,v.randomSeed);rd(r,v.InitialModule);rd(r,v.ShapeModule);rd(r,v.EmissionModule);rd(r,v.SizeModule);rd(r,v.RotationModule);rd(r,v.ColorModule);rd(r,v.UVModule);rd(r,v.VelocityModule);rd(r,v.InheritVelocityModule);rd(r,v.LifetimeByEmitterSpeedModule);rd(r,v.ForceModule);rd(r,v.ExternalForcesModule);rd(r,v.ClampVelocityModule);rd(r,v.NoiseModule);rd(r,v.SizeBySpeedModule);rd(r,v.RotationBySpeedModule);rd(r,v.ColorBySpeedModule);rd(r,v.CollisionModule);rd(r,v.TriggerModule);rd(r,v.SubModule);rd(r,v.LightsModule);rd(r,v.TrailModule);rd(r,v.CustomDataModule);}
template<class F> void refs(N_ParticleSystem&v,F&f){refs(v.m_GameObject,f);refs(v.moveWithCustomTransform,f);refs(v.ShapeModule,f);refs(v.UVModule,f);refs(v.ExternalForcesModule,f);refs(v.CollisionModule,f);refs(v.TriggerModule,f);refs(v.SubModule,f);refs(v.LightsModule,f);}
struct N_ParticleSystemRenderer {
    Obj* m_GameObject{};
    u8 m_Enabled{};
    u8 m_CastShadows{};
    u8 m_ReceiveShadows{};
    u8 m_DynamicOccludee{};
    u8 m_StaticShadowCaster{};
    u8 m_MotionVectors{};
    u8 m_LightProbeUsage{};
    u8 m_ReflectionProbeUsage{};
    u8 m_RayTracingMode{};
    u8 m_RayTraceProcedural{};
    u8 m_RayTracingAccelStructBuildFlagsOverride{};
    u8 m_RayTracingAccelStructBuildFlags{};
    u8 m_SmallMeshCulling{};
    i16 m_ForceMeshLod{};
    float m_MeshLodSelectionBias{};
    u32 m_RenderingLayerMask{};
    i32 m_RendererPriority{};
    u16 m_LightmapIndex{};
    u16 m_LightmapIndexDynamic{};
    V4 m_LightmapTilingOffset{};
    V4 m_LightmapTilingOffsetDynamic{};
    std::vector<Obj*> m_Materials;
    S_StaticBatchInfo m_StaticBatchInfo;
    Obj* m_StaticBatchRoot{};
    Obj* m_ProbeAnchor{};
    Obj* m_LightProbeVolumeOverride{};
    i32 m_SortingLayerID{};
    i16 m_SortingLayer{};
    i16 m_SortingOrder{};
    i32 m_MaskInteraction{};
    u16 m_RenderMode{};
    u8 m_MeshDistribution{};
    u8 m_SortMode{};
    float m_MinParticleSize{};
    float m_MaxParticleSize{};
    float m_CameraVelocityScale{};
    float m_VelocityScale{};
    float m_LengthScale{};
    float m_SortingFudge{};
    float m_NormalDirection{};
    float m_ShadowBias{};
    i32 m_RenderAlignment{};
    V3 m_Pivot{};
    V3 m_Flip{};
    u8 m_EnableGPUInstancing{};
    u8 m_ApplyActiveColorSpace{};
    u8 m_AllowRoll{};
    u8 m_FreeformStretching{};
    u8 m_RotateWithStretchDirection{};
    u8 m_UseCustomVertexStreams{};
    std::vector<u8> m_VertexStreams;
    u8 m_UseCustomTrailVertexStreams{};
    std::vector<u8> m_TrailVertexStreams;
    Obj* m_Mesh{};
    Obj* m_Mesh1{};
    Obj* m_Mesh2{};
    Obj* m_Mesh3{};
    float m_MeshWeighting{};
    float m_MeshWeighting1{};
    float m_MeshWeighting2{};
    float m_MeshWeighting3{};
};
inline void rd(Rd&r,N_ParticleSystemRenderer&v){rd(r,v.m_GameObject);rd(r,v.m_Enabled);rd(r,v.m_CastShadows);rd(r,v.m_ReceiveShadows);rd(r,v.m_DynamicOccludee);rd(r,v.m_StaticShadowCaster);rd(r,v.m_MotionVectors);rd(r,v.m_LightProbeUsage);rd(r,v.m_ReflectionProbeUsage);rd(r,v.m_RayTracingMode);rd(r,v.m_RayTraceProcedural);rd(r,v.m_RayTracingAccelStructBuildFlagsOverride);rd(r,v.m_RayTracingAccelStructBuildFlags);rd(r,v.m_SmallMeshCulling);r.al();rd(r,v.m_ForceMeshLod);r.al();rd(r,v.m_MeshLodSelectionBias);rd(r,v.m_RenderingLayerMask);rd(r,v.m_RendererPriority);rd(r,v.m_LightmapIndex);rd(r,v.m_LightmapIndexDynamic);rd(r,v.m_LightmapTilingOffset);rd(r,v.m_LightmapTilingOffsetDynamic);rd(r,v.m_Materials);r.al();rd(r,v.m_StaticBatchInfo);rd(r,v.m_StaticBatchRoot);rd(r,v.m_ProbeAnchor);rd(r,v.m_LightProbeVolumeOverride);r.al();rd(r,v.m_SortingLayerID);rd(r,v.m_SortingLayer);rd(r,v.m_SortingOrder);r.al();rd(r,v.m_MaskInteraction);r.al();rd(r,v.m_RenderMode);rd(r,v.m_MeshDistribution);rd(r,v.m_SortMode);rd(r,v.m_MinParticleSize);rd(r,v.m_MaxParticleSize);rd(r,v.m_CameraVelocityScale);rd(r,v.m_VelocityScale);rd(r,v.m_LengthScale);rd(r,v.m_SortingFudge);rd(r,v.m_NormalDirection);rd(r,v.m_ShadowBias);rd(r,v.m_RenderAlignment);rd(r,v.m_Pivot);rd(r,v.m_Flip);rd(r,v.m_EnableGPUInstancing);rd(r,v.m_ApplyActiveColorSpace);rd(r,v.m_AllowRoll);rd(r,v.m_FreeformStretching);rd(r,v.m_RotateWithStretchDirection);r.al();rd(r,v.m_UseCustomVertexStreams);r.al();rd(r,v.m_VertexStreams);r.al();rd(r,v.m_UseCustomTrailVertexStreams);r.al();rd(r,v.m_TrailVertexStreams);r.al();rd(r,v.m_Mesh);rd(r,v.m_Mesh1);rd(r,v.m_Mesh2);rd(r,v.m_Mesh3);rd(r,v.m_MeshWeighting);rd(r,v.m_MeshWeighting1);rd(r,v.m_MeshWeighting2);rd(r,v.m_MeshWeighting3);}
template<class F> void refs(N_ParticleSystemRenderer&v,F&f){refs(v.m_GameObject,f);refs(v.m_Materials,f);refs(v.m_StaticBatchRoot,f);refs(v.m_ProbeAnchor,f);refs(v.m_LightProbeVolumeOverride,f);refs(v.m_Mesh,f);refs(v.m_Mesh1,f);refs(v.m_Mesh2,f);refs(v.m_Mesh3,f);}
struct S_pair13 {
    Obj* first{};
    std::string second;
};
inline void rd(Rd&r,S_pair13&v){rd(r,v.first);rd(r,v.second);r.al();}
template<class F> void refs(S_pair13&v,F&f){refs(v.first,f);}
struct S_NameToObjectMap {
    std::vector<S_pair13> m_ObjectToName;
};
inline void rd(Rd&r,S_NameToObjectMap&v){rd(r,v.m_ObjectToName);}
template<class F> void refs(S_NameToObjectMap&v,F&f){refs(v.m_ObjectToName,f);}
struct N_ShaderNameRegistry {
    S_NameToObjectMap m_Shaders;
    u8 m_PreloadShaders{};
};
inline void rd(Rd&r,N_ShaderNameRegistry&v){rd(r,v.m_Shaders);rd(r,v.m_PreloadShaders);}
template<class F> void refs(N_ShaderNameRegistry&v,F&f){refs(v.m_Shaders,f);}
struct N_BuildSettings {
    std::vector<std::string> scenes;
    std::vector<std::string> preloadedPlugins;
    std::vector<std::string> enabledVRDevices;
    std::vector<std::string> buildTags;
    u8 hasPROVersion{};
    u8 isNoWatermarkBuild{};
    u8 isPrototypingBuild{};
    u8 isEducationalBuild{};
    u8 isEmbedded{};
    u8 isTrial{};
    u8 hasPublishingRights{};
    u8 hasShadows{};
    u8 hasSoftShadows{};
    u8 hasLocalLightShadows{};
    u8 hasAdvancedVersion{};
    u8 enableDynamicBatching{};
    u8 usesOnMouseEvents{};
    u8 hasClusterRendering{};
    std::string m_Version;
    std::string m_AuthToken;
    std::vector<i32> m_GraphicsAPIs;
};
inline void rd(Rd&r,N_BuildSettings&v){rd(r,v.scenes);r.al();rd(r,v.preloadedPlugins);r.al();rd(r,v.enabledVRDevices);r.al();rd(r,v.buildTags);r.al();rd(r,v.hasPROVersion);rd(r,v.isNoWatermarkBuild);rd(r,v.isPrototypingBuild);rd(r,v.isEducationalBuild);rd(r,v.isEmbedded);rd(r,v.isTrial);rd(r,v.hasPublishingRights);rd(r,v.hasShadows);rd(r,v.hasSoftShadows);rd(r,v.hasLocalLightShadows);rd(r,v.hasAdvancedVersion);rd(r,v.enableDynamicBatching);rd(r,v.usesOnMouseEvents);rd(r,v.hasClusterRendering);r.al();rd(r,v.m_Version);r.al();rd(r,v.m_AuthToken);r.al();rd(r,v.m_GraphicsAPIs);r.al();}
template<class F> void refs(N_BuildSettings&,F&){}
#define NATIVE_CLASSES(X) X(1,GameObject) X(4,Transform) X(20,Camera) X(21,Material) X(23,MeshRenderer) X(28,Texture2D) X(33,MeshFilter) X(43,Mesh) X(48,Shader) X(49,TextAsset) X(54,Rigidbody) X(64,MeshCollider) X(65,BoxCollider) X(74,AnimationClip) X(81,AudioListener) X(82,AudioSource) X(83,AudioClip) X(84,RenderTexture) X(91,AnimatorController) X(95,Animator) X(96,TrailRenderer) X(108,Light) X(111,Animation) X(115,MonoScript) X(120,LineRenderer) X(128,Font) X(135,SphereCollider) X(137,SkinnedMeshRenderer) X(142,AssetBundle) X(147,ResourceManager) X(198,ParticleSystem) X(199,ParticleSystemRenderer) X(94,ShaderNameRegistry) X(141,BuildSettings)
