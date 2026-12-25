#!/usr/bin/env python

env = SConscript("godot-cpp/SConstruct")

env.Append(CPPDEFINES=["GODOT_SAFE_RESOURCE_STANDALONE"])
env.Append(CPPPATH=["dummy_dry_extra/"])

env.Tool("godot4_cpp_ext", toolpath=["godot4-cpp-ext/tools"])

main_sources = SConscript("./SCsub", {"env": env})
sources = env.InitDRY(main_sources, no_pch=env.get("no_pch", False))

if env["target"] in ["editor", "template_debug"]:
	doc_data = env.GodotCPPDocData("src/gen/doc_data.gen.cpp", source=Glob("doc_classes/*.xml"))
	sources.append(doc_data)

if env["platform"] == "macos":
	library = env.SharedLibrary(
		"project/bin/libgodotsaferesource.{}.{}.framework/libgodotsaferesource.{}.{}".format(
			env["platform"], env["target"], env["platform"], env["target"]
		),
		source=sources,
	)
elif env["platform"] == "ios":
	if env["ios_simulator"]:
		library = env.StaticLibrary(
			"project/bin/libgodotsaferesource.{}.{}.simulator.a".format(env["platform"], env["target"]),
			source=sources,
		)
	else:
		library = env.StaticLibrary(
			"project/bin/libgodotsaferesource.{}.{}.a".format(env["platform"], env["target"]),
			source=sources,
		)
else:
	library = env.SharedLibrary(
		"project/bin/libgodotsaferesource{}{}".format(env["suffix"], env["SHLIBSUFFIX"]),
		source=sources,
	)

env.NoCache(library)
Default(library)
