# при запуске редактора импортирует всё из SourceArt (уже импортированное пропускает)
import os, unreal

def run_import(path, dest):
    t = unreal.AssetImportTask()
    for k, v in dict(filename=path, destination_path=dest, automated=True, save=True, replace_existing=True).items():
        t.set_editor_property(k, v)
    unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([t])

def import_all():
    src = os.path.join(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()), "SourceArt")
    lib = unreal.EditorAssetLibrary
    for f in sorted(os.listdir(src)):
        if f.endswith(".wav") and not lib.does_asset_exist("/Game/Art/" + f[:-4]):
            run_import(os.path.join(src, f), "/Game/Art")
    for f in sorted(os.listdir(os.path.join(src, "Models"))):
        name, ext = os.path.splitext(f)
        dest = "/Game/Art/Models/" + name
        if ext.lower() not in (".glb", ".gltf", ".fbx") or lib.does_directory_exist(dest):
            continue
        run_import(os.path.join(src, "Models", f), dest)
    import_petrovich(src)

def import_petrovich(src):
    lib = unreal.EditorAssetLibrary
    # старый FBX-импортёр: он умеет грузить анимацию на готовый скелет
    unreal.SystemLibrary.execute_console_command(None, "Interchange.FeatureFlags.Import.FBX False")
    for file, asset, with_mesh in (("Injured_Run", "A_Run", True), ("Walking", "A_Walk", False), ("Idle", "A_Idle", False)):
        if lib.does_asset_exist("/Game/Art/" + asset):
            continue
        ui = unreal.FbxImportUI()
        ui.set_editor_property("import_mesh", with_mesh)
        ui.set_editor_property("import_as_skeletal", True)
        ui.set_editor_property("import_animations", True)
        ui.set_editor_property("automated_import_should_detect_type", False)
        ui.set_editor_property("mesh_type_to_import", unreal.FBXImportType.FBXIT_SKELETAL_MESH if with_mesh else unreal.FBXImportType.FBXIT_ANIMATION)
        if not with_mesh:
            ui.set_editor_property("skeleton", unreal.load_asset("/Game/Art/SK_Petrovich").get_editor_property("skeleton"))
        dest = "/Game/Art/Pet/" + file
        t = unreal.AssetImportTask()
        for k, v in dict(filename=os.path.join(src, "Anims", file + ".fbx"), destination_path=dest, automated=True, save=True, replace_existing=True, options=ui).items():
            t.set_editor_property(k, v)
        unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([t])
        for a in lib.list_assets(dest):
            obj = unreal.load_asset(a)
            if with_mesh and isinstance(obj, unreal.SkeletalMesh):
                lib.rename_asset(a.split(".")[0], "/Game/Art/SK_Petrovich")
            elif isinstance(obj, unreal.AnimSequence):
                lib.rename_asset(a.split(".")[0], "/Game/Art/" + asset)
    lib.save_directory("/Game/Art")

handle = None
def tick(_):
    if unreal.AssetRegistryHelpers.get_asset_registry().is_loading_assets():
        return
    unreal.unregister_slate_post_tick_callback(handle)
    import_all()

handle = unreal.register_slate_post_tick_callback(tick)
